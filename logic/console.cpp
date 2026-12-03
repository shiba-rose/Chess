// Консоль для ручной проверки логики.
// Хранит доску и состояние, позволяет их менять, вызывать функции
// анализатора, манипулятора и Game и читать поля результатов.
//
// Сборка: add_executable(console console.cpp) + линковка с chess_logic.
// Собирать в Debug: внутренние assert логики при неверной позиции завершают программу.

#include <array>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "types.h"
#include "move.h"
#include "State.h"
#include "Board.h"
#include "Game.h"
#include "BoardManipulator.h"

#ifdef _WIN32
#include <windows.h>
#endif

// Внутренние функции анализатора (работает, пока namespace в Analyzer.cpp именованный)
namespace anon_namespace
{
    std::vector<Move>   get_with_collisions_moves(const Board&, Coord);
    std::vector<Move>   get_with_logic_moves(const Board&, const State&, Coord);
    bool                is_cell_attack(const Board&, Coord, Color);
    std::array<bool, 2> is_in_check(const Board&);   // [0] белые, [1] чёрные
}
namespace an = anon_namespace;

using std::cout;
using Tokens = std::vector<std::string>;

// ---------------- текущая позиция и откат ----------------

static Board g_board;
static State g_state;
static std::vector<std::pair<Board, State>> g_undo;

static void save() { g_undo.emplace_back(g_board, g_state); }

// ---------------- печать ----------------

static char fig_char(Figure f)
{
    const char* letters = ".pnbrqk";    // порядок как в FigureType
    char ch = letters[static_cast<int>(f.type)];
    if (f.type != FigureType::None && f.color == Color::White)
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    return ch;
}

static const char* type_name(FigureType t)
{
    switch (t)
    {
        case FigureType::None:   return "None";
        case FigureType::Pawn:   return "Pawn";
        case FigureType::Knight: return "Knight";
        case FigureType::Bishop: return "Bishop";
        case FigureType::Rook:   return "Rook";
        case FigureType::Queen:  return "Queen";
        case FigureType::King:   return "King";
    }
    return "?";
}

static const char* color_name(Color c) { return c == Color::White ? "White" : "Black"; }

static const char* kind_name(MoveKind k)
{
    switch (k)
    {
        case MoveKind::Turn:          return "Turn";
        case MoveKind::Break:         return "Break";
        case MoveKind::EnPassant:     return "EnPassant";
        case MoveKind::ShortCastling: return "ShortCastling";
        case MoveKind::LongCastling:  return "LongCastling";
    }
    return "?";
}

static const char* outcome_name(Outcome o)
{
    switch (o)
    {
        case Outcome::Done:          return "Done";
        case Outcome::Check:         return "Check";
        case Outcome::Checkmate:     return "Checkmate";
        case Outcome::Stalemate:     return "Stalemate";
        case Outcome::Draw:          return "Draw";
        case Outcome::NeedPromotion: return "NeedPromotion";
        case Outcome::Impossible:    return "Impossible";
    }
    return "?";
}

static const char* status_name(GameStatus s)
{
    switch (s)
    {
        case GameStatus::InProgress: return "InProgress";
        case GameStatus::Checkmate:  return "Checkmate";
        case GameStatus::Stalemate:  return "Stalemate";
        case GameStatus::Draw:       return "Draw";
    }
    return "?";
}

// "(6,4) e2"
static std::string cs(Coord c)
{
    std::string s = "(" + std::to_string(c.row) + "," + std::to_string(c.col) + ")";
    if (Board::is_inside(c))
    {
        s += ' ';
        s += static_cast<char>('a' + c.col);
        s += static_cast<char>('0' + (8 - c.row));
    }
    return s;
}

static void print_board(const Board& b)
{
    cout << "     0 1 2 3 4 5 6 7\n";
    for (int r = 0; r < 8; ++r)
    {
        cout << "  " << r << "  ";
        for (int c = 0; c < 8; ++c)
            cout << fig_char(b.at({r, c}).figure) << ' ';
        cout << "  " << (8 - r) << "\n";
    }
    cout << "     a b c d e f g h\n";
    cout << "  (заглавные белые, строчные чёрные)\n";
}

static void print_state(const State& s)
{
    cout << "current_move:        " << color_name(s.current_move) << "\n";
    cout << "status:              " << status_name(s.status) << "\n";
    cout << "ply_count:           " << s.ply_count << "\n";
    cout << "en_passant_target:   " << cs(s.en_passant_target) << "\n";
    cout << "white_king_moved:    " << s.white_king_moved << "\n";
    cout << "black_king_moved:    " << s.black_king_moved << "\n";
    cout << "white_rook_a_moved:  " << s.white_rook_a_moved << "\n";
    cout << "white_rook_h_moved:  " << s.white_rook_h_moved << "\n";
    cout << "black_rook_a_moved:  " << s.black_rook_a_moved << "\n";
    cout << "black_rook_h_moved:  " << s.black_rook_h_moved << "\n";
    cout << "captured_figures:   ";
    for (const Figure& f : s.captured_figures) cout << ' ' << fig_char(f);
    cout << "  (" << s.captured_figures.size() << ")\n";
}

static void print_moves(const std::vector<Move>& v)
{
    cout << "ходов: " << v.size() << "\n";
    for (const Move& m : v)
    {
        cout << "  " << cs(m.from) << " -> " << cs(m.to) << "  " << kind_name(m.kind);
        if (m.kind == MoveKind::EnPassant)
            cout << "  (берёт пешку на " << cs(m.enpassant) << ")";
        cout << "\n";
    }
}

static void print_result(const MoveResult& r)
{
    cout << "outcome:       " << outcome_name(r.outcome) << "\n";
    cout << "changed_cells:";
    for (Coord c : r.changed_cells) cout << ' ' << cs(c);
    cout << "\n";
    if (r.outcome == Outcome::Check)
        cout << "check_cell:    " << cs(r.check_cell) << "\n";
}

// ---------------- разбор ввода ----------------

static Tokens split(const std::string& line)
{
    Tokens t;
    std::istringstream in(line);
    std::string w;
    while (in >> w) t.push_back(w);
    return t;
}

// Координата: "e2" или два числа "6 4". Сдвигает индекс i.
static bool read_coord(const Tokens& t, std::size_t& i, Coord& out)
{
    if (i >= t.size()) { cout << "нужна координата\n"; return false; }

    const std::string& s = t[i];
    if (s.size() == 2 && s[0] >= 'a' && s[0] <= 'h' && s[1] >= '1' && s[1] <= '8')
    {
        out = Coord{8 - (s[1] - '0'), s[0] - 'a'};
        ++i;
        return true;
    }

    if (i + 1 >= t.size()) { cout << "нужна координата: e2 или два числа (ряд колонка)\n"; return false; }

    char* e1 = nullptr;
    char* e2 = nullptr;
    long r = std::strtol(t[i].c_str(), &e1, 10);
    long c = std::strtol(t[i + 1].c_str(), &e2, 10);
    if (*e1 != '\0' || *e2 != '\0') { cout << "не число в координате\n"; return false; }

    Coord res{static_cast<int>(r), static_cast<int>(c)};
    if (!Board::is_inside(res)) { cout << "координата вне доски\n"; return false; }

    out = res;
    i += 2;
    return true;
}

static FigureType parse_type(const std::string& s)
{
    if (s.empty()) return FigureType::None;
    switch (std::tolower(static_cast<unsigned char>(s[0])))
    {
        case 'p': return FigureType::Pawn;
        case 'n': return FigureType::Knight;
        case 'b': return FigureType::Bishop;
        case 'r': return FigureType::Rook;
        case 'q': return FigureType::Queen;
        case 'k': return FigureType::King;
    }
    return FigureType::None;
}

static bool parse_color(const std::string& s, Color& out)
{
    if (s == "w" || s == "white") { out = Color::White; return true; }
    if (s == "b" || s == "black") { out = Color::Black; return true; }
    return false;
}

static bool* flag_ptr(const std::string& name)
{
    if (name == "wk")  return &g_state.white_king_moved;
    if (name == "bk")  return &g_state.black_king_moved;
    if (name == "wra") return &g_state.white_rook_a_moved;
    if (name == "wrh") return &g_state.white_rook_h_moved;
    if (name == "bra") return &g_state.black_rook_a_moved;
    if (name == "brh") return &g_state.black_rook_h_moved;
    return nullptr;
}

static int last_row(Color c) { return c == Color::White ? 0 : 7; }

// Предусловия, которые в логике проверяются через assert: проверяем сами,
// чтобы консоль не завершалась.
static bool own_figure_at(Coord c, Figure& out)
{
    out = g_board.at(c).figure;
    if (out.type == FigureType::None)
    {
        cout << "на " << cs(c) << " нет фигуры\n";
        return false;
    }
    if (out.color != g_state.current_move)
    {
        cout << "на " << cs(c) << " фигура не того цвета (ходят " << color_name(g_state.current_move) << ")\n";
        return false;
    }
    return true;
}

static bool opponent_not_in_check()
{
    std::array<bool, 2> ch = an::is_in_check(g_board);
    if (ch[static_cast<int>(invert_color(g_state.current_move))])
    {
        cout << "позиция невозможна: король соперника под шахом при ходе "
             << color_name(g_state.current_move) << " (в слое с логикой на это assert)\n";
        return false;
    }
    return true;
}

static void print_help()
{
    cout <<
        "Координата: e2 или два числа (ряд колонка), (0,0) это левый верхний угол.\n"
        "Тип фигуры: p n b r q k. Цвет: w или b.\n"
        "\n"
        "Просмотр\n"
        "  show                       доска\n"
        "  state                      поля State\n"
        "  cell <коорд>               поля клетки\n"
        "Редактирование позиции\n"
        "  new                        начальная позиция и State по умолчанию\n"
        "  clear                      пустая доска\n"
        "  put <коорд> <тип> <цвет>   поставить фигуру\n"
        "  del <коорд>                убрать фигуру\n"
        "  turn <w|b>                 чей ход\n"
        "  flag <wk|bk|wra|wrh|bra|brh> <0|1>   флаги рокировки (король или ладья ходили)\n"
        "  enp <коорд>|none           en_passant_target (координата пешки, которую берут)\n"
        "  ply <число>                ply_count\n"
        "  status <inprogress|checkmate|stalemate|draw>\n"
        "  undo                       откатить последнее изменение\n"
        "Анализатор\n"
        "  raw <коорд>                ходы фигуры с учётом препятствий (слой 2)\n"
        "  moves <коорд>              легальные ходы с рокировкой, на проходе, шахом (слой 3)\n"
        "  attack <коорд> <w|b>       атакована ли клетка фигурами цвета\n"
        "  check                      шах белым и чёрным\n"
        "Выполнение ходов\n"
        "  play <откуда> <куда> [тип]   ход по анализатору + BoardManipulator (меняет доску и очередь,\n"
        "                               флаги State не обновляются)\n"
        "  move <откуда> <куда> [тип]   ход через Game::try_move (пока заглушка)\n"
        "  gmoves <коорд>             Game::legal_moves_from\n"
        "  help, quit\n";
}

// ---------------- команды ----------------

static void cmd_play(const Tokens& t)
{
    std::size_t i = 1;
    Coord from{}, to{};
    if (!read_coord(t, i, from) || !read_coord(t, i, to)) return;
    FigureType promo = (i < t.size()) ? parse_type(t[i]) : FigureType::None;

    if (g_state.status != GameStatus::InProgress) { cout << "партия окончена\n"; return; }
    Figure f{};
    if (!own_figure_at(from, f) || !opponent_not_in_check()) return;

    std::vector<Move> moves = an::get_with_logic_moves(g_board, g_state, from);
    const Move* found = nullptr;
    for (const Move& m : moves)
        if (m.to == to) { found = &m; break; }

    if (!found) { cout << "Impossible: такого хода нет среди легальных\n"; return; }

    Move m = *found;
    bool promotes = f.type == FigureType::Pawn && to.row == last_row(f.color);
    if (promotes && promo == FigureType::None) { cout << "NeedPromotion: укажите тип (q r b n)\n"; return; }
    if (promotes && (promo == FigureType::Pawn || promo == FigureType::King))
    { cout << "превращение в пешку или короля запрещено\n"; return; }
    if (!promotes && promo != FigureType::None) { cout << "тип превращения указан, а превращения нет\n"; return; }
    if (promotes) m.promtion = Figure{promo, f.color};

    save();
    BoardManipulator::apply(g_board, m);
    g_state.current_move = invert_color(g_state.current_move);
    ++g_state.ply_count;

    cout << "применено: " << cs(m.from) << " -> " << cs(m.to) << "  " << kind_name(m.kind)
         << "  (обновлены доска и очередь, остальные поля State не менялись)\n";
}

static void cmd_move(const Tokens& t)
{
    std::size_t i = 1;
    Coord from{}, to{};
    if (!read_coord(t, i, from) || !read_coord(t, i, to)) return;
    FigureType promo = (i < t.size()) ? parse_type(t[i]) : FigureType::None;

    if (g_state.status != GameStatus::InProgress) { cout << "партия окончена\n"; return; }
    Figure f{};
    if (!own_figure_at(from, f)) return;
    if (promo == FigureType::Pawn || promo == FigureType::King)
    { cout << "превращение в пешку или короля запрещено\n"; return; }
    if (promo != FigureType::None &&
        !(f.type == FigureType::Pawn && to.row == last_row(f.color)))
    { cout << "promotion передан, а превращения нет\n"; return; }

    save();
    Game game(g_board, g_state);
    MoveResult r = game.try_move(from, to, promo);
    g_board = game.board();
    g_state = game.state();
    print_result(r);
}

static void cmd_gmoves(const Tokens& t)
{
    std::size_t i = 1;
    Coord c{};
    if (!read_coord(t, i, c)) return;
    if (g_state.status != GameStatus::InProgress) { cout << "партия окончена\n"; return; }
    Figure f{};
    if (!own_figure_at(c, f)) return;

    Game game(g_board, g_state);
    std::vector<Coord> v = game.legal_moves_from(c);
    cout << "клеток: " << v.size() << "\n";
    for (Coord x : v) cout << "  " << cs(x) << "\n";
}

static void run(const Tokens& t)
{
    const std::string& cmd = t[0];
    std::size_t i = 1;
    Coord c{};

    if (cmd == "help" || cmd == "?")       { print_help(); }
    else if (cmd == "show")                { print_board(g_board); }
    else if (cmd == "state")               { print_state(g_state); }
    else if (cmd == "cell")
    {
        if (!read_coord(t, i, c)) return;
        Cell cell = g_board.at(c);
        cout << "figure.type:  " << type_name(cell.figure.type) << "\n";
        cout << "figure.color: " << color_name(cell.figure.color) << "\n";
        cout << "coord:        " << cs(cell.coord) << "\n";
        cout << "is_empty():   " << cell.is_empty() << "\n";
    }
    else if (cmd == "new")                 { save(); g_board = Board(); g_state = State(); }
    else if (cmd == "clear")               { save(); g_board.clear(); }
    else if (cmd == "put")
    {
        if (!read_coord(t, i, c)) return;
        if (i + 1 >= t.size()) { cout << "put <коорд> <тип> <цвет>\n"; return; }
        FigureType ft = parse_type(t[i]);
        Color col{};
        if (ft == FigureType::None || !parse_color(t[i + 1], col)) { cout << "неверный тип или цвет\n"; return; }
        save();
        g_board.add_figure(c, Figure{ft, col});
    }
    else if (cmd == "del")
    {
        if (!read_coord(t, i, c)) return;
        save();
        g_board.delete_figure(c);
    }
    else if (cmd == "turn")
    {
        Color col{};
        if (t.size() < 2 || !parse_color(t[1], col)) { cout << "turn <w|b>\n"; return; }
        save();
        g_state.current_move = col;
    }
    else if (cmd == "flag")
    {
        bool* p = (t.size() >= 3) ? flag_ptr(t[1]) : nullptr;
        if (!p) { cout << "flag <wk|bk|wra|wrh|bra|brh> <0|1>\n"; return; }
        save();
        *p = (t[2] != "0");
    }
    else if (cmd == "enp")
    {
        if (t.size() >= 2 && t[1] == "none") { save(); g_state.en_passant_target = Coord{-1, -1}; return; }
        if (!read_coord(t, i, c)) return;
        save();
        g_state.en_passant_target = c;
    }
    else if (cmd == "ply")
    {
        if (t.size() < 2) { cout << "ply <число>\n"; return; }
        save();
        g_state.ply_count = std::atoi(t[1].c_str());
    }
    else if (cmd == "status")
    {
        if (t.size() < 2) { cout << "status <inprogress|checkmate|stalemate|draw>\n"; return; }
        save();
        if      (t[1] == "inprogress") g_state.status = GameStatus::InProgress;
        else if (t[1] == "checkmate")  g_state.status = GameStatus::Checkmate;
        else if (t[1] == "stalemate")  g_state.status = GameStatus::Stalemate;
        else if (t[1] == "draw")       g_state.status = GameStatus::Draw;
        else cout << "неизвестный статус\n";
    }
    else if (cmd == "undo")
    {
        if (g_undo.empty()) { cout << "откатывать нечего\n"; return; }
        g_board = g_undo.back().first;
        g_state = g_undo.back().second;
        g_undo.pop_back();
    }
    else if (cmd == "raw")
    {
        if (!read_coord(t, i, c)) return;
        Figure f = g_board.at(c).figure;
        if (f.type == FigureType::None) { cout << "на " << cs(c) << " нет фигуры\n"; return; }
        print_moves(an::get_with_collisions_moves(g_board, c));
    }
    else if (cmd == "moves")
    {
        if (!read_coord(t, i, c)) return;
        Figure f{};
        if (!own_figure_at(c, f) || !opponent_not_in_check()) return;
        print_moves(an::get_with_logic_moves(g_board, g_state, c));
    }
    else if (cmd == "attack")
    {
        if (!read_coord(t, i, c)) return;
        Color col{};
        if (i >= t.size() || !parse_color(t[i], col)) { cout << "attack <коорд> <w|b>\n"; return; }
        cout << cs(c) << (an::is_cell_attack(g_board, c, col) ? " атакована " : " не атакована ")
             << "фигурами " << color_name(col) << "\n";
    }
    else if (cmd == "check")
    {
        std::array<bool, 2> ch = an::is_in_check(g_board);
        cout << "шах белым:  " << ch[0] << "\n";
        cout << "шах чёрным: " << ch[1] << "\n";
    }
    else if (cmd == "play")                { cmd_play(t); }
    else if (cmd == "move")                { cmd_move(t); }
    else if (cmd == "gmoves")              { cmd_gmoves(t); }
    else                                   { cout << "неизвестная команда, help для списка\n"; }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // иначе русский текст в консоли превращается в кракозябры
#endif
    cout << "Консоль логики шахмат. help для списка команд, quit для выхода.\n";
    print_board(g_board);

    std::string line;
    while (true)
    {
        cout << "> ";
        if (!std::getline(std::cin, line)) break;

        Tokens t = split(line);
        if (t.empty()) continue;
        if (t[0] == "quit" || t[0] == "exit") break;

        run(t);
    }
    return 0;
}