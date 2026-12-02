
#include <vector>
#include <array>
#include <cassert>

#include "move.h"
#include "Board.h"
#include "State.h"
#include "types.h"
#include "Analyzer.h"
#include "BoardManipulator.h"

// Внутренняя реализации анализатора

namespace anon_namespace
{

enum class RayType { Simple, OnlyTurn, OnlyBreak };

using flags_check = std::array<bool, 2>;
using flags_control_check = std::array<bool, 2>;

struct Ray 
{
    Ray(RayType type) : type(type) {}
    Ray(Coord coord, RayType type) : coords({coord}), type(type) {}

    std::vector<Coord> coords {};
    RayType type = RayType::Simple;
};

// Заметим что смещения белых и черных пешек отлчиаются только знаком
// Направления движения фигур

// индекс = FigureType: None, Pawn, Knight, Bishop, Rook, Queen, King
const std::array<std::vector<Offset>, 7> Directions = {{
    {},                                              // None
    {},                                              // Pawn (отдельно)
    { {1,2},{2,1},{2,-1},{1,-2},{-1,-2},{-2,-1},{-2,1},{-1,2} },  // Knight
    { {1,1},{1,-1},{-1,1},{-1,-1} },                 // Bishop
    { {1,0},{-1,0},{0,1},{0,-1} },                   // Rook
    { {1,1},{1,-1},{-1,1},{-1,-1},{1,0},{-1,0},{0,1},{0,-1} },    // Queen
    { {1,1},{1,-1},{-1,1},{-1,-1},{1,0},{-1,0},{0,1},{0,-1} }     // King без рокировки
}};

Offset shift_king_short_catling = {2, 0};
Offset shift_king_long_catling = {-2, 0};
Offset shift_white_pawn_eat_left = {1, -1};
Offset shift_white_pawn_eat_right = {1, 1};

// Объявления основных функций

std::vector<Ray> get_clean_board_moves(Coord c, Figure figure);
std::vector<Move> get_with_collisions_moves(const Board& board, Coord c, Figure figure);
std::vector<Move> get_with_logic_moves(const Board& board, const State& state, Coord c, Figure figure);

// Служебные функции

bool is_sliding(FigureType t)
{
    return t == FigureType::Bishop || t == FigureType::Rook || t == FigureType::Queen;
}

Move make_move(Coord from, Coord to, MoveKind kind)
{
    Move move {};

    move.from = from;
    move.to = to;
    move.kind = kind;

    return move;
}

// Функции мелкой логики

Cell find_first_figure(const Board& board, Figure figure)
{
    for (Cell c : board.cells())
    {
        if (c.figure == figure)
            return c;
    }
    return Cell{Figure{}, {-1, -1}}; // Исключение
}

std::vector<Cell> find_all_figure(const Board& board, Figure figure)
{
    std::vector<Cell> result = {};
    for (Cell c : board.cells())
    {
        if (c.figure == figure)
            result.push_back(c);
    }
    return result;
}

// клетка атакована фигурой цвета attacker_color 
// количество боев фигур определенного цвета на клетку
bool is_cell_attack(const Board& board, Coord coord, Color attacker_color) 
{
    Board new_board = board;
    
    new_board.add_figure(coord, 
        Figure {FigureType::Queen, invert_color(attacker_color)}
    );

    for (const Cell& cell_iter : new_board.cells())
    {
        if (cell_iter.is_empty() || cell_iter.coord == coord)
            continue;
        
        Figure figure = cell_iter.figure;
        if (figure.color != attacker_color) continue;

        std::vector<Move> moves = get_with_collisions_moves(
            new_board, cell_iter.coord, figure
        );

        for (const Move& move : moves)
        {
            if (move.kind != MoveKind::Break) continue; 
            if (move.to == coord)
            {
                return true;
            } 
        }
    }
    return false;
}

flags_check is_in_check(const Board& board)
{
    flags_check result = {false, false};
    flags_control_check control = {true, true};

    Cell king_white_cell = find_first_figure(
        board, Figure {FigureType::King, Color::White}
    );
    Cell king_black_cell = find_first_figure(
        board, Figure {FigureType::King, Color::Black}
    );

    if (king_white_cell.coord == Coord {-1, -1})
        control[0] = false;
    
    if (king_black_cell.coord == Coord {-1, -1})
        control[1] = false;    
 
    result = {
        control[0] && is_cell_attack(board, king_white_cell.coord, Color::Black), 
        control[1] && is_cell_attack(board, king_black_cell.coord, Color::White)
    };

    return result;
}

bool is_long_castling(const Board& board, const State& state, Coord pos)
{
    Color color = board.at(pos).figure.color;

    if (
        (color == Color::White && (state.white_king_moved || state.white_rook_a_moved)) ||
        (color == Color::Black && (state.black_king_moved || state.black_rook_a_moved))
    )
        return false;

    Offset shift = {0, -1};

    if (is_cell_attack(board, pos, invert_color(color)))
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;

    return true;
}

bool is_short_castling(const Board& board, const State& state, Coord pos)
{
    Color color = board.at(pos).figure.color;

    if (
        (color == Color::White && (state.white_king_moved || state.white_rook_h_moved)) ||
        (color == Color::Black && (state.black_king_moved || state.black_rook_h_moved))
    )
        return false;

    Offset shift = {0, -1};

    if (is_cell_attack(board, pos, invert_color(color)))
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;

    return true;
}

bool is_enpassant(const Board& board, const State& state, Coord pos)
{
    if (state.en_passant_target == Coord {-1, -1})
        return false;

    Offset offset_enp = state.en_passant_target - pos;

    if (
        (std::abs(offset_enp.dcol) != 1) ||
        (offset_enp.drow != 0) 
    )
        return false;

    return true;
}

// Основновные функции

std::vector<Ray> get_clean_board_moves(Coord c, Figure figure)
{
    const std::vector<Offset>& directions = Directions[static_cast<std::size_t>(figure.type)];
    std::vector<Ray> rays;

    if (figure.type == FigureType::Pawn)
    {
        Offset pawn_shift = {figure.color == Color::Black ? 1 : -1, 0};
        Offset pawn_shift_eat_1 = pawn_shift + Offset {0, 1};
        Offset pawn_shift_eat_2 = pawn_shift - Offset {0, 1};

        Ray ray_turn = Ray {RayType::OnlyTurn};

        if (Board::is_inside(c + pawn_shift))
            ray_turn.coords.push_back(c + pawn_shift);

        if (
            (c.row == 1 && figure.color == Color::Black) || 
            (c.row == 6 && figure.color == Color::White)
        )
        {
            ray_turn.coords.push_back(c + (pawn_shift * 2));
        }
        

        Ray eat_1 = Ray {c + pawn_shift_eat_1, RayType::OnlyBreak};
        Ray eat_2 = Ray {c + pawn_shift_eat_2, RayType::OnlyBreak};

        rays.push_back(ray_turn);

        if (Board::is_inside(eat_1.coords[0]))
            rays.push_back(eat_1);

        if (Board::is_inside(eat_2.coords[0]))
            rays.push_back(eat_2);

        return rays;
    }

    int max_shift = is_sliding(figure.type) ? 7 : 1;

    for (Offset dir : directions)
    {
        Ray ray = {RayType::Simple};

        for (int i = 1; i <= max_shift; ++i)
        {
            if (Board::is_inside(c + (dir * i)))
            {
                ray.coords.push_back(c + (dir * i));
                continue;
            }
            break;
        }
        rays.push_back(ray);
    }

    return rays;
}

// любой ход на клетку с чужой фигурой помечен как Break, включая взятие короля;
// ход пешки вперёд не генерируется на занятую клетку, а по диагонали генерируется 
// только при наличии там чужой фигуры 

std::vector<Move> get_with_collisions_moves(const Board& board, Coord c, Figure figure)
{
    std::vector<Ray> clean_board_moves = get_clean_board_moves(c, figure);
    std::vector<Move> moves;

    for (const Ray& ray : clean_board_moves)
    {
        if (ray.type == RayType::Simple)
        {
            for (Coord c_new : ray.coords)
            {
                Cell cell = board.at(c_new);
                if (cell.is_empty())
                {
                    moves.push_back(make_move(c, c_new, MoveKind::Turn));
                    continue;
                }

                if (cell.figure.color != figure.color)
                {
                    moves.push_back(make_move(c, c_new, MoveKind::Break));
                    break;
                } else break;
            }
        } 
        else if (ray.type == RayType::OnlyTurn)
        {
            for (Coord c_new : ray.coords)
            {
                Cell cell = board.at(c_new);
                if (cell.is_empty())
                {
                    moves.push_back(make_move(c, c_new, MoveKind::Turn));
                } else break;
            }
        }
        else if (ray.type == RayType::OnlyBreak)
        {
            for (Coord c_new : ray.coords)
            {
                Cell cell = board.at(c_new);
                if (!cell.is_empty() && cell.figure.color != figure.color)
                {
                    moves.push_back(make_move(c, c_new, MoveKind::Break));
                } 
            }
        }
    }
    
    return moves;
}

std::vector<Move> get_with_logic_moves(const Board& board, const State& state, Coord c, Figure figure)
{
    std::vector<Move> result = {};
    // 1 - Проверка возможности хода по состоянию
    // вдруг сейчас шах и так ходить нельзя. ход который делаем должен 
    // вести к исчезновению шаха

    // Иницаилизация состояния
    // Задаю флаги проверки что бы по нескольку раз не просчитывать условия

    flags_check checks = is_in_check(board);
    Color play_color = state.current_move;

    int index_color = int(play_color);
    int index_invert_color = int(invert_color(play_color));

    // Следующий ход, а король соперника остался под шахом.
    assert(checks[index_invert_color]);
    // Фигура не текущего цвета
    assert(figure.color == play_color);

    std::vector<Move> raw_move = get_with_collisions_moves(board, c, figure);

    // Обработка рокировки
    if (figure.type == FigureType::King)
    {
        if (is_long_castling(board, state, c))
        {
            raw_move.push_back(make_move(c, c + shift_king_long_catling, MoveKind::LongCastling));
        }
        if (is_short_castling(board, state, c))
        {
            raw_move.push_back(make_move(c, c + shift_king_short_catling, MoveKind::ShortCastling));
        }
    }
   
    if (figure.type == FigureType::Pawn)
    {
        int k = (figure.color == Color::Black) ? -1 : 1;
        if (is_enpassant(board, state, c))
        {
            Move new_move = Move {};

            new_move.from = c;
            new_move.to = c + shift_white_pawn_eat_left*k;

            if (new_move.to.col != state.en_passant_target.col)
                new_move.to = c + shift_white_pawn_eat_left*k;
                
            new_move.enpassant = state.en_passant_target;
            new_move.kind = MoveKind::EnPassant;

            raw_move.push_back(new_move);
        }
    }

    for (Move& move : raw_move)
    {
        Board new_board = board;
        BoardManipulator::apply(new_board, move);

        flags_check new_checks = is_in_check(new_board);

        // проверяем наличе шаха после хода
        if (new_checks[index_color]) continue;

        result.push_back(move);
    }

}

}

namespace Analyzer
{
// Функции поиска хода
Move get_correct_move(const Board& board, const State& state, Coord c1, Coord c2)
{
    for (Move move : get_legal_moves(board, state, c1))
    {
        if (move.to == c2)
            return move;
    }
}

std::vector<Move> get_legal_moves(const Board&, const State&, Coord c1)
{

}
    
// Функции анализа позиции
MoveStatus get_move_status(const Board& board, const State& state, Move move)
{
//     Board new_board = board;
//     State new_state = state;

//     StateManipulator::update_state(new_state, move);
//     BoardManipulator::apply(new_board, move);
    // не закончено
}

GameStatus get_game_status(const Board&, const State&)
{

}

}

