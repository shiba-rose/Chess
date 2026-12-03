#include <iostream>

#include "types.h"
#include "move.h"
#include "Board.h"
#include "BoardManipulator.h"

static int g_failed = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            ++g_failed;                                                    \
            std::cout << "FAIL " << __FILE__ << ":" << __LINE__            \
                      << "  " #cond << "\n";                               \
        }                                                                  \
    } while (0)

// ---------- помощники ----------

static bool same_cell(const Cell& a, const Cell& b)
{
    if (a.is_empty() && b.is_empty()) return true;   // у пустых цвет не важен
    return a.figure.type == b.figure.type && a.figure.color == b.figure.color;
}

// Сравнивает всю доску и печатает, какие клетки отличаются
static bool same_board(const Board& actual, const Board& expected)
{
    bool ok = true;
    for (int i = 0; i < 64; ++i)
    {
        if (!same_cell(actual.cells()[i], expected.cells()[i]))
        {
            Coord c = Board::coord_of(i);
            std::cout << "  differs at (" << c.row << ", " << c.col << ")\n";
            ok = false;
        }
    }
    return ok;
}

static Move make_move(MoveKind kind, Coord from, Coord to)
{
    Move m{};
    m.kind = kind;
    m.from = from;
    m.to   = to;
    return m;
}

// Пустая доска с двумя королями в углах и "прохожей" фигурой посередине.
// Прохожая фигура нужна, чтобы убедиться, что манипулятор не трогает лишнее.
static Board base_board()
{
    Board b;
    b.clear();
    b.add_figure({7, 0}, {FigureType::King,   Color::White});
    b.add_figure({0, 7}, {FigureType::King,   Color::Black});
    b.add_figure({3, 3}, {FigureType::Bishop, Color::Black});
    return b;
}

// ---------- обычные ходы ----------

static void test_simple_move()
{
    Board b = base_board();
    b.add_figure({6, 4}, {FigureType::Pawn, Color::White});

    Board expected = b;
    expected.delete_figure({6, 4});
    expected.add_figure({5, 4}, {FigureType::Pawn, Color::White});

    BoardManipulator::apply(b, make_move(MoveKind::Turn, {6, 4}, {5, 4}));

    CHECK(same_board(b, expected));
}

static void test_capture()
{
    Board b = base_board();
    b.add_figure({4, 4}, {FigureType::Rook,   Color::White});
    b.add_figure({2, 4}, {FigureType::Knight, Color::Black});

    Board expected = b;
    expected.delete_figure({4, 4});
    expected.add_figure({2, 4}, {FigureType::Rook, Color::White});   // съеденный конь исчез

    BoardManipulator::apply(b, make_move(MoveKind::Break, {4, 4}, {2, 4}));

    CHECK(same_board(b, expected));
}

static void test_move_in_initial_position()
{
    Board b;                                        // начальная расстановка, 32 фигуры
    Board expected = b;
    expected.delete_figure({6, 4});
    expected.add_figure({4, 4}, {FigureType::Pawn, Color::White});

    BoardManipulator::apply(b, make_move(MoveKind::Turn, {6, 4}, {4, 4}));

    CHECK(same_board(b, expected));                 // остальные 31 фигура на местах
}

// ---------- превращение ----------

static void test_promotion_white()
{
    Board b = base_board();
    b.add_figure({1, 4}, {FigureType::Pawn, Color::White});

    Board expected = b;
    expected.delete_figure({1, 4});
    expected.add_figure({0, 4}, {FigureType::Queen, Color::White});

    Move m = make_move(MoveKind::Turn, {1, 4}, {0, 4});
    m.promtion = Figure{FigureType::Queen, Color::White};
    BoardManipulator::apply(b, m);

    CHECK(same_board(b, expected));
}

static void test_promotion_black()
{
    Board b = base_board();
    b.add_figure({6, 4}, {FigureType::Pawn, Color::Black});

    Board expected = b;
    expected.delete_figure({6, 4});
    expected.add_figure({7, 4}, {FigureType::Rook, Color::Black});

    Move m = make_move(MoveKind::Turn, {6, 4}, {7, 4});
    m.promtion = Figure{FigureType::Rook, Color::Black};
    BoardManipulator::apply(b, m);

    CHECK(same_board(b, expected));
}

static void test_promotion_with_capture()
{
    Board b = base_board();
    b.add_figure({1, 4}, {FigureType::Pawn, Color::White});
    b.add_figure({0, 5}, {FigureType::Rook, Color::Black});   // пешка берёт ладью по диагонали

    Board expected = b;
    expected.delete_figure({1, 4});
    expected.add_figure({0, 5}, {FigureType::Knight, Color::White});

    Move m = make_move(MoveKind::Break, {1, 4}, {0, 5});
    m.promtion = Figure{FigureType::Knight, Color::White};
    BoardManipulator::apply(b, m);

    CHECK(same_board(b, expected));
}

// ---------- взятие на проходе ----------

static void test_en_passant_white()
{
    // белая пешка на e5 (3,4), чёрная только что прошла d7-d5 и стоит на d5 (3,3)
    Board b;
    b.clear();
    b.add_figure({7, 0}, {FigureType::King, Color::White});
    b.add_figure({0, 7}, {FigureType::King, Color::Black});
    b.add_figure({3, 4}, {FigureType::Pawn, Color::White});
    b.add_figure({3, 3}, {FigureType::Pawn, Color::Black});

    Board expected = b;
    expected.delete_figure({3, 4});
    expected.delete_figure({3, 3});                                   // чужая пешка снята не с клетки to
    expected.add_figure({2, 3}, {FigureType::Pawn, Color::White});

    Move m = make_move(MoveKind::EnPassant, {3, 4}, {2, 3});
    m.enpassant = {3, 3};
    BoardManipulator::apply(b, m);

    CHECK(same_board(b, expected));
}

static void test_en_passant_black()
{
    // чёрная пешка на d4 (4,3), белая только что прошла e2-e4 и стоит на e4 (4,4)
    Board b;
    b.clear();
    b.add_figure({7, 0}, {FigureType::King, Color::White});
    b.add_figure({0, 7}, {FigureType::King, Color::Black});
    b.add_figure({4, 3}, {FigureType::Pawn, Color::Black});
    b.add_figure({4, 4}, {FigureType::Pawn, Color::White});

    Board expected = b;
    expected.delete_figure({4, 3});
    expected.delete_figure({4, 4});
    expected.add_figure({5, 4}, {FigureType::Pawn, Color::Black});

    Move m = make_move(MoveKind::EnPassant, {4, 3}, {5, 4});
    m.enpassant = {4, 4};
    BoardManipulator::apply(b, m);

    CHECK(same_board(b, expected));
}

// ---------- рокировки ----------

// color: чей король рокируется, is_short: короткая (в сторону h) или длинная (в сторону a)
static void run_castling_test(Color color, bool is_short)
{
    int row = (color == Color::White) ? 7 : 0;
    Color other = (color == Color::White) ? Color::Black : Color::White;
    int other_row = (color == Color::White) ? 0 : 7;

    Coord king_from = {row, 4};
    Coord king_to   = {row, is_short ? 6 : 2};
    Coord rook_from = {row, is_short ? 7 : 0};
    Coord rook_to   = {row, is_short ? 5 : 3};

    Board b;
    b.clear();
    b.add_figure(king_from, {FigureType::King, color});
    b.add_figure(rook_from, {FigureType::Rook, color});
    b.add_figure({other_row, 4}, {FigureType::King, other});          // король соперника
    b.add_figure({3, 3}, {FigureType::Bishop, other});                // прохожая фигура

    Board expected = b;
    expected.delete_figure(king_from);
    expected.delete_figure(rook_from);
    expected.add_figure(king_to, {FigureType::King, color});
    expected.add_figure(rook_to, {FigureType::Rook, color});

    MoveKind kind = is_short ? MoveKind::ShortCastling : MoveKind::LongCastling;
    BoardManipulator::apply(b, make_move(kind, king_from, king_to));

    CHECK(same_board(b, expected));
}

int main()
{
    test_simple_move();
    test_capture();
    test_move_in_initial_position();
    test_promotion_white();
    test_promotion_black();
    test_promotion_with_capture();
    test_en_passant_white();
    test_en_passant_black();

    run_castling_test(Color::White, true);
    run_castling_test(Color::White, false);
    run_castling_test(Color::Black, true);
    run_castling_test(Color::Black, false);

    if (g_failed == 0)
        std::cout << "ALL OK\n";
    else
        std::cout << g_failed << " check(s) failed\n";
    return g_failed == 0 ? 0 : 1;
}