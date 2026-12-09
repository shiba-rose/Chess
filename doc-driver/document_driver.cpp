#include "document_driver.h"
#include "doc-drv-err.h"
#include "serialization.h"
#include "../logic/errors.h"
#include <nlohmann/json.hpp>

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
using json = nlohmann::json;

/*----------------------------------------------------------------------
                        Вспомогательные функции
----------------------------------------------------------------------*/

namespace
{

FigureType get_figure_type_from_p_request(MoveStatus ms)
{
    switch (ms)
    {
        case MoveStatus::PQueen:
            return FigureType::Queen;
        case MoveStatus::PBishop:
            return FigureType::Bishop;
        case MoveStatus::PRook:
            return FigureType::Rook;
        case MoveStatus::PKnight:
            return FigureType::Knight;
        default:
            throw FileError("invalid move in file");
    }
}

// Открывает файл и разбирает JSON. Любая проблема -> FileError.
json read_json_file(const fs::path& path)
{
    std::ifstream in(path);
    if (!in.is_open())
        throw FileError("cannot open file: " + path.string());

    try
    {
        return json::parse(in);
    }
    catch (const json::exception& e)
    {
        throw FileError("bad json in " + path.string() + ": " + e.what());
    }
}

// Собирает текст слота. Ошибки библиотеки превращает в FileError.
// Строка собирается ДО открытия файла: если dump бросит исключение,
// на диске ничего не тронуто.
std::string make_slot_json(const std::string& name,
                           const std::vector<MoveRec>& history,
                           double time_white,               
                           double time_black        )
{
    try
    {
        json j;
        j["name"] = name;
        j["time_white"] = time_white;
        j["time_black"] = time_black;
        j["history"] = history;
        return j.dump(2);
    }
    catch (const json::exception& e)
    {
        throw FileError(std::string("cannot build json: ") + e.what());
    }
}

// Безопасная запись: сначала во временный файл рядом, потом rename.
// На диске всегда либо старая целая версия, либо новая целая.
void write_file_atomic(const fs::path& target, const std::string& content)
{
    fs::path tmp = target;
    tmp += ".tmp";

    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out.is_open())
            throw FileError("cannot create temp file: " + tmp.string());

        out << content;
        out.close();

        if (!out)
        {
            std::error_code ec;
            fs::remove(tmp, ec);
            throw FileError("write failed: " + tmp.string());
        }
    }

    std::error_code ec;
    fs::rename(tmp, target, ec);
    if (ec)
    {
        std::error_code ec2;
        fs::remove(tmp, ec2);
        throw FileSysError("rename failed: " + ec.message());
    }
}

} // namespace

/*----------------------------------------------------------------------
                                Slot
----------------------------------------------------------------------*/

Slot::Slot(fs::path path, size_t num)
    : path_(std::move(path)), number_(num)
{
    try
    {
        json j = read_json_file(path_);
        name_ = j.at("name").get<std::string>();
        time_white = j.at("time_white").get<double>();
        time_black = j.at("time_black").get<double>();

        if (time_white < 0 || time_black < 0) throw FileError("uncorrect time in file");
    }
    catch (const json::exception& e)
    {
        throw FileError("bad slot file " + path_.string() + ": " + e.what());
    }
}

Slot::Slot(fs::path path, size_t num, std::string name, double time_white, double time_black)
    : path_(std::move(path)), name_(std::move(name)), number_(num)
{
    if (time_white < 0 || time_black < 0) 
        throw TimeError("uncorrect time");
    
    this->time_white = time_white;
    this->time_black = time_black;
}

std::vector<MoveRec> Slot::get_move_rec() const
{
    try
    {
        return read_json_file(path_).at("history").get<std::vector<MoveRec>>();
    }
    catch (const json::exception& e)
    {
        throw FileError("bad slot file " + path_.string() + ": " + e.what());
    }
}

/*----------------------------------------------------------------------
                            Document Driver
----------------------------------------------------------------------*/

DocumentDriver::DocumentDriver(const fs::path& path)
    : general_path_(path)
{
    try
    {
        if (!fs::exists(general_path_))
            fs::create_directories(general_path_);
        if (!fs::is_directory(general_path_))
            throw PathError("not a directory");

        for (const auto& entry : fs::directory_iterator(general_path_))
        {
            if (!entry.is_regular_file()) continue;

            const fs::path& p = entry.path();

            if (p.extension() != ".json") continue;

            std::string stem = p.stem().string();

            if (!stem.starts_with(prefix_)) continue;

            std::string digits = stem.substr(prefix_.size());
            if (digits.empty()) continue;
            if (digits.find_first_not_of("0123456789") != std::string::npos) continue;
            // запрет на ведущие нули
            if (digits.size() > 1 && digits[0] == '0') continue;

            size_t num = 0;
            try
            {
                num = std::stoull(digits);
            }
            catch (const std::exception&)   // out_of_range
            {
                continue;
            }

            if (num > max_num_) max_num_ = num;

            slots_.emplace_back(p, num);
        }

        std::sort(slots_.begin(), slots_.end(),
                  [](const Slot& a, const Slot& b) { return a.number() < b.number(); });
    }
    catch (const fs::filesystem_error& e)
    {
        throw FileSysError(e.what());
    }
}

fs::path DocumentDriver::path_for_number(size_t num) const
{
    return general_path_ / (prefix_ + std::to_string(num) + ".json");
}

size_t DocumentDriver::count_slots() const
{
    return slots_.size();
}

const std::vector<Slot>& DocumentDriver::slots() const
{
    return slots_;
}

Game DocumentDriver::get_game(size_t index) const
{
    if (index >= count_slots())
        throw IndexError("index out of range");

    const std::vector<MoveRec> move_rec = slots_[index].get_move_rec();

    Game new_game = Game();

    for (const MoveRec& mr : move_rec)
    {
        try
        {
            MoveResult curr_res = new_game.try_move(mr.from, mr.to);
            switch (curr_res.outcome)
            {
                case Outcome::Done:
                case Outcome::Check:
                    break;
                case Outcome::Impossible:
                    throw FileError("invalid move in file");
                case Outcome::Checkmate:
                case Outcome::Draw:
                case Outcome::Stalemate:
                    return new_game;
                case Outcome::NeedPromotion:
                {
                    MoveResult new_res = new_game.try_move(
                        mr.from, mr.to, get_figure_type_from_p_request(mr.status_1)
                    );
                    if (new_res.outcome == Outcome::Impossible)
                        throw FileError("invalid move in file");
                    break;
                }
            }
        }
        catch (const ChessError&)
        {
            throw FileError("invalid move in file");
        }
    }

    return new_game;
}

void DocumentDriver::rec_game(size_t index, const Game& game, double time_white, double time_black)
{
    if (index >= count_slots())
        throw IndexError("index slots out of range");

    if (time_white < 0 || time_black < 0) 
        throw TimeError("uncorrect time");

    const Slot& slot = slots_[index];
    write_file_atomic(slot.path(),
                      make_slot_json(slot.name(), game.history().moves(), time_white, time_black));

    slots_[index] = Slot (slot.path(), slot.number());
}

void DocumentDriver::del_game(size_t index)
{
    if (index >= count_slots())
        throw IndexError("index slots out of range");

    const fs::path path = slots_[index].path();

    std::error_code ec;
    const bool removed = fs::remove(path, ec);
    if (ec)
        throw FileSysError("cannot remove " + path.string() + ": " + ec.message());

    // Запись о слоте убираем в любом случае: файла уже нет.
    slots_.erase(slots_.begin() + static_cast<std::ptrdiff_t>(index));

    if (!removed)
        throw FileError("file not found: " + path.string());
}

void DocumentDriver::new_save_game(
        const Game& game, const std::string& name, 
        double time_white, double time_black        )
{

    if (time_white < 0 || time_black < 0) 
        throw TimeError("uncorrect time");

    const size_t num = max_num_ + 1;
    const fs::path path = path_for_number(num);

    std::error_code ec;
    if (fs::exists(path, ec))
        throw FileError("file already exists: " + path.string());

    write_file_atomic(path, make_slot_json(name, game.history().moves(), time_white, time_black));

    // Состояние в памяти обновляем только после успешной записи.
    max_num_ = num;
    slots_.emplace_back(path, num, name, time_white, time_black);
}
