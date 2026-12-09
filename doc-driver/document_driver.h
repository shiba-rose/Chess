#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

#include "../logic/Game.h"

namespace fs = std::filesystem;

// Все пути относительно корневой папки указывать.
// JSON и псевдоним fs намеренно НЕ объявлены в этом заголовке:
// они нужны только в document_driver.cpp.

class Slot
{
public:
    // Читает название из файла (используется при сканировании папки).
    Slot(fs::path path, size_t num);

    // Файл не читает: название уже известно (после записи).
    Slot(fs::path path, size_t num, std::string name, double time_white, double time_black);

    size_t number() const { return number_; }
    const std::string& name() const { return name_; }
    const fs::path& path() const { return path_; }

    // Возвращает время записанное в слоте
    // 0 - белые; 1 - черные
    std::vector<double> get_time() const { return {time_white, time_black}; }

    // Читает историю ходов из файла слота.
    std::vector<MoveRec> get_move_rec() const;

private:
    fs::path path_ {};
    std::string name_ {};
    double time_white = 0;
    double time_black = 0;
    size_t number_ = 0;
};

class DocumentDriver
{
public:
    DocumentDriver(const fs::path& path);

    size_t count_slots() const;

    Game get_game(size_t index) const;

    void rec_game(size_t index, const Game& game, double time_white, double time_black);
    void new_save_game(const Game& game, const std::string& name, double time_white, double time_black);
    void del_game(size_t index);

    const std::vector<Slot>& slots() const;

private:
    fs::path general_path_ {};
    std::string prefix_ = "slot_";
    std::vector<Slot> slots_ {};
    size_t max_num_ {0};

    fs::path path_for_number(size_t num) const;
};
