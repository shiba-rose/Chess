#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <vector>

#include "types.h"
#include "move.h"
#include "State.h"
#include "Board.h"

// Внутренние функции анализатора. Объявления работают, пока namespace
// в Analyzer.cpp именованный.
namespace anon_namespace
{
    std::vector<Move>   get_with_collisions_moves(const Board&, Coord, Figure);
    bool                is_cell_attack(const Board&, Coord, Color);
    std::array<bool, 2> is_in_check(const Board&);   // [0] белые, [1] чёрные
    std::vector<Move>   get_with_logic_moves(const Board&, const State&, Coord, Figure);
}
using namespace anon_namespace;

static int g_failed = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            ++g_failed;                                                    \
            std::cout << "FAIL " << __FILE__ << ":" << __LINE__            \
                      << "  " #cond << "\n";                               \
        }                                                                  \
    } while (0)

// ======================= помощники =======================

static Board empty_board() { Board b; b.clear(); return b; }

static void put(Board& b, int row, int col, FigureType t, Color c)
{
    b.add_figure({row, col}, Figure{t, c});
}

static const Move* find_move(const std::vector<Move>& v, Coord to)
{
    for (const Move& m : v)
        if (m.to == to) return &m;
    return nullptr;
}

static bool has_move(const std::vector<Move>& v, Coord to)
{
    return find_move(v, to) != nullptr;
}

static bool has_kind_at(const std::vector<Move>& v, Coord to, MoveKind k)
{
    for (const Move& m : v)
        if (m.to == to && m.kind == k) return true;
    return false;
}

static bool has_kind(const std::vector<Move>& v, MoveKind k)
{
    for (const Move& m : v)
        if (m.kind == k) return true;
    return false;
}

// ходы фигуры, стоящей на клетке c (слой с коллизиями)
static std::vector<Move> collide(const Board& b, Coord c)
{
    return get_with_collisions_moves(b, c, b.at(c).figure);
}

static bool same_cell(const Cell& a, const Cell& b)
{
    if (a.is_empty() && b.is_empty()) return true;
    return a.figure.type == b.figure.type && a.figure.color == b.figure.color;
}

static bool same_board(const Board& a, const Board& b)
{
    for (int i = 0; i < 64; ++i)
        if (!same_cell(a.cells()[i], b.cells()[i])) return false;
    return true;
}

static bool coords_match(const Board& b)
{
    for (int i = 0; i < 64; ++i)
        if (!(b.cells()[i].coord == Board::coord_of(i))) return false;
    return true;
}

// ======================= инвариант координат =======================
// Анализатор берёт координату прямо из клетки, поэтому она обязана совпадать с позицией.

static void test_cell_coords_invariant()
{
    Board b;
    CHECK(coords_match(b));
    b.clear();
    CHECK(coords_match(b));
    put(b, 3, 3, FigureType::Rook, Color::White);
    b.delete_figure({3, 3});
    put(b, 0, 0, FigureType::Pawn, Color::Black);
    CHECK(coords_match(b));
    Board copy = b;
    CHECK(coords_match(copy));
}

// ======================= слой с коллизиями =======================

static void test_counts_on_empty_board()
{
    struct Case { FigureType type; Coord at; std::size_t expected; };
    const Case cases[] = {
        {FigureType::Knight, {4, 4}, 8},  {FigureType::Knight, {7, 0}, 2},
        {FigureType::Knight, {0, 0}, 2},
        {FigureType::Rook,   {4, 4}, 14}, {FigureType::Rook,   {0, 0}, 14},
        {FigureType::Bishop, {4, 4}, 13}, {FigureType::Bishop, {0, 0}, 7},
        {FigureType::Bishop, {7, 0}, 7},
        {FigureType::Queen,  {4, 4}, 27}, {FigureType::Queen,  {0, 0}, 21},
        {FigureType::King,   {4, 4}, 8},  {FigureType::King,   {0, 0}, 3},
        {FigureType::King,   {7, 4}, 5},
    };
    const std::size_t n = sizeof(cases) / sizeof(cases[0]);

    for (std::size_t i = 0; i < n; ++i)
    {
        Board b = empty_board();
        put(b, cases[i].at.row, cases[i].at.col, cases[i].type, Color::White);
        std::vector<Move> m = collide(b, cases[i].at);

        if (m.size() != cases[i].expected)
            std::cout << "  case #" << i << ": expected " << cases[i].expected
                      << ", got " << m.size() << "\n";
        CHECK(m.size() == cases[i].expected);

        bool all_turn = true;
        for (const Move& mv : m)
            if (mv.kind != MoveKind::Turn) all_turn = false;
        CHECK(all_turn);                       // на пустой доске взятий нет
    }
}

static void test_slider_stops_at_own_piece()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Rook, Color::White);
    put(b, 4, 6, FigureType::Pawn, Color::White);
    std::vector<Move> m = collide(b, {4, 4});

    CHECK(has_kind_at(m, {4, 5}, MoveKind::Turn));
    CHECK(!has_move(m, {4, 6}));               // своя фигура не цель
    CHECK(!has_move(m, {4, 7}));               // и за ней идти нельзя
    CHECK(has_move(m, {4, 0}));                // остальные направления свободны
}

static void test_slider_captures_enemy_and_stops()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Rook, Color::White);
    put(b, 4, 6, FigureType::Pawn, Color::Black);
    std::vector<Move> m = collide(b, {4, 4});

    CHECK(has_kind_at(m, {4, 5}, MoveKind::Turn));
    CHECK(has_kind_at(m, {4, 6}, MoveKind::Break));
    CHECK(!has_move(m, {4, 7}));
}

static void test_knight_ignores_blockers_and_own_targets()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Knight, Color::White);
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc)
            if (dr != 0 || dc != 0)
                put(b, 4 + dr, 4 + dc, FigureType::Pawn, Color::White);
    CHECK(collide(b, {4, 4}).size() == 8);     // соседние клетки коня не держат

    put(b, 2, 5, FigureType::Pawn, Color::White);   // своя на целевой клетке
    std::vector<Move> own = collide(b, {4, 4});
    CHECK(own.size() == 7);
    CHECK(!has_move(own, {2, 5}));

    put(b, 2, 5, FigureType::Pawn, Color::Black);   // чужая на целевой клетке
    std::vector<Move> enemy = collide(b, {4, 4});
    CHECK(enemy.size() == 8);
    CHECK(has_kind_at(enemy, {2, 5}, MoveKind::Break));
}

static void test_pawn_start_row()
{
    Board w = empty_board();
    put(w, 6, 4, FigureType::Pawn, Color::White);
    std::vector<Move> mw = collide(w, {6, 4});
    CHECK(mw.size() == 2);
    CHECK(has_kind_at(mw, {5, 4}, MoveKind::Turn));
    CHECK(has_kind_at(mw, {4, 4}, MoveKind::Turn));

    Board bl = empty_board();
    put(bl, 1, 4, FigureType::Pawn, Color::Black);
    std::vector<Move> mb = collide(bl, {1, 4});
    CHECK(mb.size() == 2);
    CHECK(has_kind_at(mb, {2, 4}, MoveKind::Turn));
    CHECK(has_kind_at(mb, {3, 4}, MoveKind::Turn));

    Board edge = empty_board();
    put(edge, 6, 0, FigureType::Pawn, Color::White);
    CHECK(collide(edge, {6, 0}).size() == 2);
}

static void test_pawn_off_start_row()
{
    Board b = empty_board();
    put(b, 5, 4, FigureType::Pawn, Color::White);
    std::vector<Move> m = collide(b, {5, 4});
    CHECK(m.size() == 1);
    CHECK(has_kind_at(m, {4, 4}, MoveKind::Turn));
}

static void test_pawn_blocked()
{
    Board adjacent = empty_board();
    put(adjacent, 6, 4, FigureType::Pawn, Color::White);
    put(adjacent, 5, 4, FigureType::Pawn, Color::Black);   // чужая впереди не берётся
    CHECK(collide(adjacent, {6, 4}).empty());

    Board far = empty_board();
    put(far, 6, 4, FigureType::Pawn, Color::White);
    put(far, 4, 4, FigureType::Knight, Color::White);      // двойной шаг закрыт
    std::vector<Move> m = collide(far, {6, 4});
    CHECK(m.size() == 1);
    CHECK(has_kind_at(m, {5, 4}, MoveKind::Turn));
}

static void test_pawn_captures()
{
    Board w = empty_board();
    put(w, 4, 4, FigureType::Pawn, Color::White);
    put(w, 3, 3, FigureType::Knight, Color::Black);
    put(w, 3, 5, FigureType::Knight, Color::Black);
    std::vector<Move> mw = collide(w, {4, 4});
    CHECK(mw.size() == 3);
    CHECK(has_kind_at(mw, {3, 4}, MoveKind::Turn));
    CHECK(has_kind_at(mw, {3, 3}, MoveKind::Break));
    CHECK(has_kind_at(mw, {3, 5}, MoveKind::Break));

    Board b = empty_board();
    put(b, 3, 4, FigureType::Pawn, Color::Black);
    put(b, 4, 3, FigureType::Knight, Color::White);
    put(b, 4, 5, FigureType::Knight, Color::White);
    std::vector<Move> mb = collide(b, {3, 4});
    CHECK(mb.size() == 3);
    CHECK(has_kind_at(mb, {4, 3}, MoveKind::Break));
    CHECK(has_kind_at(mb, {4, 5}, MoveKind::Break));
}

static void test_pawn_does_not_capture_empty_or_own_diagonal()
{
    // пустые диагонали: только ход вперёд (для обоих цветов)
    Board w = empty_board();
    put(w, 4, 4, FigureType::Pawn, Color::White);
    CHECK(collide(w, {4, 4}).size() == 1);

    Board b = empty_board();
    put(b, 4, 4, FigureType::Pawn, Color::Black);
    CHECK(collide(b, {4, 4}).size() == 1);

    // свои фигуры на диагоналях
    Board own = empty_board();
    put(own, 4, 4, FigureType::Pawn, Color::White);
    put(own, 3, 3, FigureType::Knight, Color::White);
    put(own, 3, 5, FigureType::Knight, Color::White);
    CHECK(collide(own, {4, 4}).size() == 1);

    // назад не бьёт
    Board back = empty_board();
    put(back, 4, 4, FigureType::Pawn, Color::White);
    put(back, 5, 3, FigureType::Knight, Color::Black);
    CHECK(!has_move(collide(back, {4, 4}), {5, 3}));
}

static void test_pawn_on_board_edges()
{
    Board left = empty_board();
    put(left, 4, 0, FigureType::Pawn, Color::White);
    put(left, 3, 1, FigureType::Knight, Color::Black);
    std::vector<Move> ml = collide(left, {4, 0});
    CHECK(ml.size() == 2);
    CHECK(has_kind_at(ml, {3, 1}, MoveKind::Break));

    Board right = empty_board();
    put(right, 4, 7, FigureType::Pawn, Color::White);
    put(right, 3, 6, FigureType::Knight, Color::Black);
    std::vector<Move> mr = collide(right, {4, 7});
    CHECK(mr.size() == 2);
    CHECK(has_kind_at(mr, {3, 6}, MoveKind::Break));
}

static void test_pawn_before_promotion_row()
{
    Board b = empty_board();
    put(b, 1, 4, FigureType::Pawn, Color::White);
    put(b, 0, 3, FigureType::Rook, Color::Black);
    std::vector<Move> m = collide(b, {1, 4});
    CHECK(m.size() == 2);
    CHECK(has_kind_at(m, {0, 4}, MoveKind::Turn));
    CHECK(has_kind_at(m, {0, 3}, MoveKind::Break));
}

static void test_collisions_layer_has_no_special_moves()
{
    // рокировка относится к слою с состоянием
    Board k = empty_board();
    put(k, 7, 4, FigureType::King, Color::White);
    put(k, 7, 7, FigureType::Rook, Color::White);
    put(k, 7, 0, FigureType::Rook, Color::White);
    std::vector<Move> km = collide(k, {7, 4});
    CHECK(!has_kind(km, MoveKind::ShortCastling));
    CHECK(!has_kind(km, MoveKind::LongCastling));
    CHECK(!has_move(km, {7, 6}));
    CHECK(!has_move(km, {7, 2}));

    // взятие на проходе тоже
    Board p = empty_board();
    put(p, 3, 4, FigureType::Pawn, Color::White);
    put(p, 3, 3, FigureType::Pawn, Color::Black);
    std::vector<Move> pm = collide(p, {3, 4});
    CHECK(!has_kind(pm, MoveKind::EnPassant));
    CHECK(pm.size() == 1);
}

// ======================= атака на клетку =======================

static void test_attack_by_rook()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Rook, Color::White);
    CHECK(is_cell_attack(b, {4, 0}, Color::White));    // пустая клетка
    CHECK(is_cell_attack(b, {4, 7}, Color::White));
    CHECK(is_cell_attack(b, {0, 4}, Color::White));
    CHECK(!is_cell_attack(b, {3, 3}, Color::White));   // по диагонали ладья не бьёт
    CHECK(!is_cell_attack(b, {4, 0}, Color::Black));   // цвет атакующего важен
}

static void test_attack_blocked_by_piece()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Rook, Color::White);
    put(b, 4, 2, FigureType::Pawn, Color::Black);
    CHECK(!is_cell_attack(b, {4, 0}, Color::White));   // за фигурой клетка не атакована
    CHECK(is_cell_attack(b, {4, 2}, Color::White));    // сама фигура атакована
    CHECK(is_cell_attack(b, {4, 3}, Color::White));
}

static void test_attack_protected_piece()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Rook, Color::White);
    put(b, 4, 2, FigureType::Pawn, Color::White);      // своя фигура защищена ладьёй
    CHECK(is_cell_attack(b, {4, 2}, Color::White));
}

static void test_attack_by_bishop_knight_queen()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::Bishop, Color::White);
    CHECK(is_cell_attack(b, {1, 1}, Color::White));
    CHECK(is_cell_attack(b, {7, 7}, Color::White));
    CHECK(!is_cell_attack(b, {4, 1}, Color::White));

    Board n = empty_board();
    put(n, 4, 4, FigureType::Knight, Color::White);
    CHECK(is_cell_attack(n, {2, 5}, Color::White));
    CHECK(is_cell_attack(n, {6, 3}, Color::White));
    CHECK(!is_cell_attack(n, {2, 4}, Color::White));
    CHECK(!is_cell_attack(n, {3, 4}, Color::White));

    Board q = empty_board();
    put(q, 4, 4, FigureType::Queen, Color::White);
    CHECK(is_cell_attack(q, {4, 0}, Color::White));
    CHECK(is_cell_attack(q, {0, 0}, Color::White));
    CHECK(!is_cell_attack(q, {2, 3}, Color::White));
}

static void test_attack_by_king()
{
    Board b = empty_board();
    put(b, 4, 4, FigureType::King, Color::White);
    CHECK(is_cell_attack(b, {3, 3}, Color::White));
    CHECK(is_cell_attack(b, {4, 5}, Color::White));
    CHECK(!is_cell_attack(b, {4, 6}, Color::White));   // две клетки: не атака

    // рокировочная клетка королём не атакуется
    Board c = empty_board();
    put(c, 7, 4, FigureType::King, Color::White);
    put(c, 7, 7, FigureType::Rook, Color::White);
    CHECK(!is_cell_attack(c, {7, 6}, Color::Black));
    CHECK(!is_cell_attack(c, {7, 2}, Color::White));
}

static void test_attack_by_pawn()
{
    Board w = empty_board();
    put(w, 4, 4, FigureType::Pawn, Color::White);
    CHECK(is_cell_attack(w, {3, 3}, Color::White));    // пустая диагональ
    CHECK(is_cell_attack(w, {3, 5}, Color::White));
    CHECK(!is_cell_attack(w, {3, 4}, Color::White));   // вперёд не атака
    CHECK(!is_cell_attack(w, {5, 3}, Color::White));   // назад не атака
    CHECK(!is_cell_attack(w, {5, 5}, Color::White));

    Board b = empty_board();
    put(b, 4, 4, FigureType::Pawn, Color::Black);
    CHECK(is_cell_attack(b, {5, 3}, Color::Black));
    CHECK(is_cell_attack(b, {5, 5}, Color::Black));
    CHECK(!is_cell_attack(b, {5, 4}, Color::Black));
    CHECK(!is_cell_attack(b, {3, 3}, Color::Black));

    Board edge = empty_board();
    put(edge, 4, 0, FigureType::Pawn, Color::White);
    CHECK(is_cell_attack(edge, {3, 1}, Color::White));
    CHECK(!is_cell_attack(edge, {3, 7}, Color::White)); // без заворота через край
}

static void test_attack_edge_cases()
{
    Board b = empty_board();
    CHECK(!is_cell_attack(b, {4, 4}, Color::White));   // атакующих нет
    CHECK(!is_cell_attack(b, {4, 4}, Color::Black));

    put(b, 4, 4, FigureType::Rook, Color::White);
    Board before = b;
    is_cell_attack(b, {4, 0}, Color::White);
    CHECK(same_board(b, before));                      // исходную доску не меняет
}

// ======================= шах =======================

static bool white_in_check(const Board& b) { return is_in_check(b)[0]; }
static bool black_in_check(const Board& b) { return is_in_check(b)[1]; }

static void test_check_initial_position()
{
    Board b;
    CHECK(!white_in_check(b));
    CHECK(!black_in_check(b));
}

static void test_check_by_each_piece()
{
    auto base = []() {                                  // белый король e1, чёрный в углу
        Board b = empty_board();
        put(b, 7, 4, FigureType::King, Color::White);
        put(b, 0, 0, FigureType::King, Color::Black);
        return b;
    };

    Board rook = base();
    put(rook, 0, 4, FigureType::Rook, Color::Black);
    CHECK(white_in_check(rook));
    CHECK(!black_in_check(rook));

    Board knight = base();
    put(knight, 5, 3, FigureType::Knight, Color::Black);
    CHECK(white_in_check(knight));

    Board bishop = base();
    put(bishop, 4, 1, FigureType::Bishop, Color::Black);
    CHECK(white_in_check(bishop));

    Board queen_row = base();
    put(queen_row, 7, 0, FigureType::Queen, Color::Black);
    CHECK(white_in_check(queen_row));

    Board queen_diag = base();
    put(queen_diag, 3, 0, FigureType::Queen, Color::Black);
    CHECK(white_in_check(queen_diag));

    Board no_check = base();
    put(no_check, 5, 4, FigureType::Knight, Color::Black);   // не по ходу коня
    CHECK(!white_in_check(no_check));
}

static void test_check_blocked()
{
    Board b = empty_board();
    put(b, 7, 4, FigureType::King, Color::White);
    put(b, 0, 0, FigureType::King, Color::Black);
    put(b, 0, 4, FigureType::Rook, Color::Black);
    CHECK(white_in_check(b));

    put(b, 6, 4, FigureType::Pawn, Color::White);      // своя фигура закрывает
    CHECK(!white_in_check(b));

    put(b, 6, 4, FigureType::Pawn, Color::Black);      // чужая тоже
    CHECK(!white_in_check(b));

    Board diag = empty_board();
    put(diag, 7, 4, FigureType::King, Color::White);
    put(diag, 0, 0, FigureType::King, Color::Black);
    put(diag, 4, 1, FigureType::Bishop, Color::Black);
    put(diag, 6, 3, FigureType::Knight, Color::White);
    CHECK(!white_in_check(diag));
}

static void test_check_by_pawn()
{
    Board a = empty_board();
    put(a, 7, 4, FigureType::King, Color::White);
    put(a, 0, 0, FigureType::King, Color::Black);
    put(a, 6, 3, FigureType::Pawn, Color::Black);      // бьёт по диагонали вперёд (вниз)
    CHECK(white_in_check(a));

    Board front = empty_board();
    put(front, 7, 4, FigureType::King, Color::White);
    put(front, 0, 0, FigureType::King, Color::Black);
    put(front, 6, 4, FigureType::Pawn, Color::Black);  // прямо перед королём
    CHECK(!white_in_check(front));

    Board w = empty_board();
    put(w, 0, 4, FigureType::King, Color::Black);
    put(w, 7, 7, FigureType::King, Color::White);
    put(w, 1, 3, FigureType::Pawn, Color::White);      // бьёт вверх по диагонали
    CHECK(black_in_check(w));

    Board wf = empty_board();
    put(wf, 0, 4, FigureType::King, Color::Black);
    put(wf, 7, 7, FigureType::King, Color::White);
    put(wf, 1, 4, FigureType::Pawn, Color::White);
    CHECK(!black_in_check(wf));
}

static void test_check_kings_and_missing_kings()
{
    Board adj = empty_board();
    put(adj, 7, 4, FigureType::King, Color::White);
    put(adj, 6, 4, FigureType::King, Color::Black);
    CHECK(white_in_check(adj));                        // короли бьют друг друга
    CHECK(black_in_check(adj));

    Board one = empty_board();
    put(one, 0, 0, FigureType::King, Color::Black);
    put(one, 0, 5, FigureType::Rook, Color::White);
    CHECK(!white_in_check(one));                       // белого короля нет
    CHECK(black_in_check(one));

    Board none = empty_board();
    put(none, 4, 4, FigureType::Rook, Color::White);
    CHECK(!white_in_check(none));
    CHECK(!black_in_check(none));
}

// ======================= слой с состоянием =======================
// Включается, когда get_with_logic_moves исправлена (assert про шах, return,
// направления рокировки, взятие на проходе). До этого тесты упадут или оборвут запуск.

#ifdef ANALYZER_LOGIC_TESTS

static int   back_row(Color c)  { return c == Color::White ? 7 : 0; }
static Color opposite(Color c)  { return c == Color::White ? Color::Black : Color::White; }

static State state_for(Color c) { State s; s.current_move = c; return s; }

static std::vector<Move> moves_of(const Board& b, const State& s, Coord c)
{
    return get_with_logic_moves(b, s, c, b.at(c).figure);
}

static std::size_t total_moves(const Board& b, const State& s)
{
    std::size_t n = 0;
    for (const Cell& cell : b.cells())
        if (!cell.is_empty() && cell.figure.color == s.current_move)
            n += get_with_logic_moves(b, s, cell.coord, cell.figure).size();
    return n;
}

static void test_initial_position_move_count()
{
    CHECK(total_moves(Board{}, state_for(Color::White)) == 20);
    CHECK(total_moves(Board{}, state_for(Color::Black)) == 20);
}

// ---- рокировка ----

// король e и ладьи a, h своего цвета; король соперника в стороне
static Board castling_board(Color c)
{
    Board b = empty_board();
    int r = back_row(c);
    put(b, r, 4, FigureType::King, c);
    put(b, r, 0, FigureType::Rook, c);
    put(b, r, 7, FigureType::Rook, c);
    put(b, 4, 0, FigureType::King, opposite(c));
    return b;
}

static std::vector<Move> king_moves(const Board& b, const State& s, Color c)
{
    return moves_of(b, s, {back_row(c), 4});
}

static bool can_short(const std::vector<Move>& m, Color c)
{
    return has_kind_at(m, {back_row(c), 6}, MoveKind::ShortCastling);
}

static bool can_long(const std::vector<Move>& m, Color c)
{
    return has_kind_at(m, {back_row(c), 2}, MoveKind::LongCastling);
}

// ладья соперника на своей линии, бьёт всю вертикаль col вниз до нашего ряда
static void enemy_rook_on_file(Board& b, Color c, int col)
{
    put(b, back_row(opposite(c)), col, FigureType::Rook, opposite(c));
}

static void test_castling_for(Color c)
{
    int r = back_row(c);

    { // всё свободно
        Board b = castling_board(c);
        auto m = king_moves(b, state_for(c), c);
        CHECK(can_short(m, c));
        CHECK(can_long(m, c));
    }
    { // король ходил
        Board b = castling_board(c);
        State s = state_for(c);
        (c == Color::White ? s.white_king_moved : s.black_king_moved) = true;
        auto m = king_moves(b, s, c);
        CHECK(!can_short(m, c));
        CHECK(!can_long(m, c));
    }
    { // ладья h ходила
        Board b = castling_board(c);
        State s = state_for(c);
        if (c == Color::White) s.white_rook_h_moved = true; else s.black_rook_h_moved = true;
        auto m = king_moves(b, s, c);
        CHECK(!can_short(m, c));
        CHECK(can_long(m, c));
    }
    { // ладья a ходила
        Board b = castling_board(c);
        State s = state_for(c);
        if (c == Color::White) s.white_rook_a_moved = true; else s.black_rook_a_moved = true;
        auto m = king_moves(b, s, c);
        CHECK(can_short(m, c));
        CHECK(!can_long(m, c));
    }
    for (int col : {5, 6}) { // занято между королём и ладьёй h
        Board b = castling_board(c);
        put(b, r, col, FigureType::Knight, c);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_short(m, c));
        CHECK(can_long(m, c));
    }
    for (int col : {1, 2, 3}) { // занято между королём и ладьёй a (в том числе b)
        Board b = castling_board(c);
        put(b, r, col, FigureType::Knight, c);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_long(m, c));
        CHECK(can_short(m, c));
    }
    { // король под шахом
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 4);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_short(m, c));
        CHECK(!can_long(m, c));
    }
    { // король проходит через атакованную клетку f
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 5);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_short(m, c));
        CHECK(can_long(m, c));
    }
    { // король проходит через атакованную клетку d
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 3);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_long(m, c));
        CHECK(can_short(m, c));
    }
    { // король встаёт на атакованную клетку g
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 6);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_short(m, c));
    }
    { // король встаёт на атакованную клетку c
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 2);
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_long(m, c));
    }
    { // атакована клетка b: длинная рокировка разрешена
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 1);
        auto m = king_moves(b, state_for(c), c);
        CHECK(can_long(m, c));
    }
    { // атакована сама ладья: рокировка разрешена
        Board b = castling_board(c);
        enemy_rook_on_file(b, c, 7);
        auto m = king_moves(b, state_for(c), c);
        CHECK(can_short(m, c));
    }
    { // в углу нет своей ладьи, хотя флаг не стоит (ладью съели)
        Board b = castling_board(c);
        b.delete_figure({r, 7});
        auto m = king_moves(b, state_for(c), c);
        CHECK(!can_short(m, c));
        CHECK(can_long(m, c));

        put(b, r, 7, FigureType::Knight, opposite(c));
        auto m2 = king_moves(b, state_for(c), c);
        CHECK(!can_short(m2, c));
    }
}

static void test_castling()
{
    test_castling_for(Color::White);
    test_castling_for(Color::Black);
}

// ---- взятие на проходе ----
// Значение en_passant_target здесь трактуется как координата пешки,
// которая только что сделала двойной шаг (так её удаляет манипулятор).

static Board en_passant_board()
{
    Board b = empty_board();
    put(b, 7, 0, FigureType::King, Color::White);
    put(b, 0, 7, FigureType::King, Color::Black);
    return b;
}

static void test_en_passant_white()
{
    Board b = en_passant_board();
    put(b, 3, 4, FigureType::Pawn, Color::White);
    put(b, 3, 3, FigureType::Pawn, Color::Black);
    State s = state_for(Color::White);
    s.en_passant_target = Coord{3, 3};

    auto m = moves_of(b, s, {3, 4});
    CHECK(has_kind_at(m, {2, 3}, MoveKind::EnPassant));
    const Move* mv = find_move(m, {2, 3});
    CHECK(mv != nullptr && mv->enpassant == Coord{3, 3});
    CHECK(has_kind_at(m, {2, 4}, MoveKind::Turn));      // обычный ход вперёд остался
}

static void test_en_passant_other_side_and_black()
{
    Board right = en_passant_board();
    put(right, 3, 4, FigureType::Pawn, Color::White);
    put(right, 3, 5, FigureType::Pawn, Color::Black);
    State sr = state_for(Color::White);
    sr.en_passant_target = Coord{3, 5};
    CHECK(has_kind_at(moves_of(right, sr, {3, 4}), {2, 5}, MoveKind::EnPassant));

    Board black = en_passant_board();
    put(black, 4, 4, FigureType::Pawn, Color::Black);
    put(black, 4, 3, FigureType::Pawn, Color::White);
    State sb = state_for(Color::Black);
    sb.en_passant_target = Coord{4, 3};
    CHECK(has_kind_at(moves_of(black, sb, {4, 4}), {5, 3}, MoveKind::EnPassant));
}

static void test_en_passant_not_available()
{
    Board b = en_passant_board();
    put(b, 3, 4, FigureType::Pawn, Color::White);
    put(b, 3, 3, FigureType::Pawn, Color::Black);

    // цели нет (состояние по умолчанию)
    CHECK(!has_kind(moves_of(b, state_for(Color::White), {3, 4}), MoveKind::EnPassant));

    // цель не рядом
    State far = state_for(Color::White);
    far.en_passant_target = Coord{3, 2};
    CHECK(!has_kind(moves_of(b, far, {3, 4}), MoveKind::EnPassant));

    // цель в другом ряду
    State other_row = state_for(Color::White);
    other_row.en_passant_target = Coord{2, 3};
    CHECK(!has_kind(moves_of(b, other_row, {3, 4}), MoveKind::EnPassant));
}

static void test_en_passant_exposing_king_is_illegal()
{
    // после взятия обе пешки уходят с ряда 3, и ладья бьёт короля по горизонтали
    Board b = empty_board();
    put(b, 3, 0, FigureType::King, Color::White);
    put(b, 3, 4, FigureType::Pawn, Color::White);
    put(b, 3, 3, FigureType::Pawn, Color::Black);
    put(b, 3, 7, FigureType::Rook, Color::Black);
    put(b, 0, 6, FigureType::King, Color::Black);
    State s = state_for(Color::White);
    s.en_passant_target = Coord{3, 3};

    auto m = moves_of(b, s, {3, 4});
    CHECK(!has_kind(m, MoveKind::EnPassant));
    CHECK(has_kind_at(m, {2, 4}, MoveKind::Turn));     // остальные ходы пешки на месте
}

// ---- фильтр по шаху ----

static void test_pinned_pieces()
{
    Board knight = empty_board();
    put(knight, 7, 4, FigureType::King, Color::White);
    put(knight, 6, 4, FigureType::Knight, Color::White);
    put(knight, 0, 4, FigureType::Rook, Color::Black);
    put(knight, 0, 0, FigureType::King, Color::Black);
    CHECK(moves_of(knight, state_for(Color::White), {6, 4}).empty());

    Board rook = empty_board();
    put(rook, 7, 4, FigureType::King, Color::White);
    put(rook, 6, 4, FigureType::Rook, Color::White);
    put(rook, 0, 4, FigureType::Rook, Color::Black);
    put(rook, 0, 0, FigureType::King, Color::Black);
    auto m = moves_of(rook, state_for(Color::White), {6, 4});
    CHECK(m.size() == 6);                              // только вдоль линии связки
    CHECK(has_kind_at(m, {0, 4}, MoveKind::Break));
    CHECK(!has_move(m, {6, 3}));
    CHECK(!has_move(m, {6, 5}));
}

static void test_check_evasion()
{
    Board b = empty_board();
    put(b, 7, 4, FigureType::King, Color::White);
    put(b, 6, 0, FigureType::Rook, Color::White);
    put(b, 0, 4, FigureType::Rook, Color::Black);
    put(b, 0, 0, FigureType::King, Color::Black);
    State s = state_for(Color::White);

    auto rook = moves_of(b, s, {6, 0});
    CHECK(rook.size() == 1);                           // только закрыть линию
    CHECK(has_move(rook, {6, 4}));

    auto king = moves_of(b, s, {7, 4});
    CHECK(king.size() == 4);
    CHECK(has_move(king, {7, 3}));
    CHECK(has_move(king, {7, 5}));
    CHECK(has_move(king, {6, 3}));
    CHECK(has_move(king, {6, 5}));
    CHECK(!has_move(king, {6, 4}));                    // та же линия
}

static void test_king_and_protected_pieces()
{
    Board protect = empty_board();
    put(protect, 7, 4, FigureType::King, Color::White);
    put(protect, 6, 4, FigureType::Rook, Color::Black);
    put(protect, 3, 1, FigureType::Bishop, Color::Black);   // защищает ладью
    put(protect, 0, 0, FigureType::King, Color::Black);
    CHECK(!has_move(moves_of(protect, state_for(Color::White), {7, 4}), {6, 4}));

    Board free = empty_board();
    put(free, 7, 4, FigureType::King, Color::White);
    put(free, 6, 4, FigureType::Rook, Color::Black);        // без защиты
    put(free, 0, 0, FigureType::King, Color::Black);
    CHECK(has_kind_at(moves_of(free, state_for(Color::White), {7, 4}), {6, 4}, MoveKind::Break));
}

#endif // ANALYZER_LOGIC_TESTS

// ======================= запуск =======================

int main()
{
    test_cell_coords_invariant();

    test_counts_on_empty_board();
    test_slider_stops_at_own_piece();
    test_slider_captures_enemy_and_stops();
    test_knight_ignores_blockers_and_own_targets();
    test_pawn_start_row();
    test_pawn_off_start_row();
    test_pawn_blocked();
    test_pawn_captures();
    test_pawn_does_not_capture_empty_or_own_diagonal();
    test_pawn_on_board_edges();
    test_pawn_before_promotion_row();
    test_collisions_layer_has_no_special_moves();

    test_attack_by_rook();
    test_attack_blocked_by_piece();
    test_attack_protected_piece();
    test_attack_by_bishop_knight_queen();
    test_attack_by_king();
    test_attack_by_pawn();
    test_attack_edge_cases();

    test_check_initial_position();
    test_check_by_each_piece();
    test_check_blocked();
    test_check_by_pawn();
    test_check_kings_and_missing_kings();

#ifdef ANALYZER_LOGIC_TESTS
    test_initial_position_move_count();
    test_castling();
    test_en_passant_white();
    test_en_passant_other_side_and_black();
    test_en_passant_not_available();
    test_en_passant_exposing_king_is_illegal();
    test_pinned_pieces();
    test_check_evasion();
    test_king_and_protected_pieces();
#endif

    if (g_failed == 0)
        std::cout << "ALL OK\n";
    else
        std::cout << g_failed << " check(s) failed\n";
    return g_failed == 0 ? 0 : 1;
}