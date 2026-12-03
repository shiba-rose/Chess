
#include <vector>
#include <array>
#include <cassert>
#include <cstdlib>
#include <algorithm>

#include "move.h"
#include "Board.h"
#include "State.h"
#include "types.h"
#include "Analyzer.h"
#include "BoardManipulator.h"
#include "errors.h"

// Внутренняя реализации анализатора

namespace anon_namespace
{

enum class RayType { Simple, OnlyTurn, OnlyBreak };

struct Ray 
{
    Ray(RayType type) : type(type) {}
    Ray(Coord coord, RayType type) : coords({coord}), type(type) {}

    std::vector<Coord> coords {};
    RayType type = RayType::Simple;
};

enum class TypeCastling { Long, Short };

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

std::vector<Offset> shift_king_castling = {{0, -2}, {0, 2}};

Offset shift_white_pawn_eat_left = {-1, 1};
Offset shift_white_pawn_eat_right = {-1, -1};

// Наборы фигур при которых выиграть невозможно

std::vector<std::vector<Figure>> draw_sets_figure = {
    {
        Figure {FigureType::King, Color::White},  Figure {FigureType::King, Color::Black}
    },
    {
        Figure {FigureType::King, Color::White},  Figure {FigureType::King, Color::Black},
        Figure {FigureType::Bishop, Color::White}
    },
    {
        Figure {FigureType::King, Color::White},  Figure {FigureType::King, Color::Black},
        Figure {FigureType::Bishop, Color::Black}
    },
    {
        Figure {FigureType::King, Color::White},  Figure {FigureType::King, Color::Black},
        Figure {FigureType::Knight, Color::White}
    },
    {
        Figure {FigureType::King, Color::White},  Figure {FigureType::King, Color::Black},
        Figure {FigureType::Knight, Color::Black}
    }
};

// Объявления основных функций

std::vector<Ray> get_clean_board_moves(Coord c, Figure figure);
std::vector<Move> get_with_collisions_moves(const Board& board, Coord c);
std::vector<Move> get_with_logic_moves(const Board& board, const State& state, Coord c);

// Служебные функции

// Добивает вектор до нужно длины
template<typename T>
std::vector<T> fill_vector_for_len(std::vector<T>& a, int len, T base_elem)
{
    if (a.size() >= len) return a;
    int q_need_elem = len - a.size();
    for (int i = 0; i<q_need_elem;++i)
    {
        a.push_back(base_elem);
    }
    return a;
}

// Проверка на свопадение как мульти множеств (порядок не важен, кол-во важно)
template<typename T>
bool is_vector_eq_as_multiset(const std::vector<T>& a, const std::vector<T>& b)
{
    return std::is_permutation(a.begin(), a.end(), b.begin(), b.end()); // C++14
}

// Возвращает вектор всех фигур на доске
std::vector<Figure> get_figures_from_board(const Board& b)
{
    std::vector<Figure> result = {};
    for(Cell cell : b.cells())
    {
        if (cell.is_empty())
            continue;

        result.push_back(cell.figure);
    }
    return result;
}

bool is_type_figure(const Board& board, Coord c, FigureType type)
{
    return board.at(c).figure.type == type;
}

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

// Ищет заданную фигуру на доске
// Если не нашла возвращает {-1, -1}
Cell find_first_figure(const Board& board, Figure figure)
{
    for (Cell c : board.cells())
    {
        if (c.figure == figure)
            return c;
    }
    throw FigureNotFoundError("figure not be find");
}

// клетка атакована фигурой цвета attacker_color 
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
            new_board, cell_iter.coord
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

// Вовзарщает под шахом ли король цвета c
bool is_in_check_by_color(const Board& b, Color c)
{
    try 
    {
        Cell king_cell = find_first_figure(b, Figure {FigureType::King, c});
        if (is_cell_attack(b, king_cell.coord, invert_color(c)))
            return true;
        return false;
    } 
    catch (FigureNotFoundError)
    {
        throw InvalidPositionError("king not be find");
    }
}

// Возможна ли длинная рокировка pos - позиция короля
bool is_castling_by_type(const Board& board, const State& state, TypeCastling tp)
{
    Coord pos = find_first_figure(board, Figure {FigureType::King, state.current_move}).coord;
    Color color = state.current_move;

    Offset shift = {0, -1}; // Изначаль шифт для длинной рокировки для короткой поменяем 

    if (tp == TypeCastling::Long)
    {
        if (
            (color == Color::White && (state.white_king_moved || state.white_rook_a_moved)) ||
            (color == Color::Black && (state.black_king_moved || state.black_rook_a_moved))
        )
            return false;
    } else 
    {
        if (
                (color == Color::White && (state.white_king_moved || state.white_rook_h_moved)) ||
                (color == Color::Black && (state.black_king_moved || state.black_rook_h_moved)) 
            )
            return false;

        shift = {0, 1};
    }

    

    if (is_cell_attack(board, pos, invert_color(color)))
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;
    pos += shift;
    if (is_cell_attack(board, pos, invert_color(color)) || !board.at(pos).is_empty())
        return false;
    pos += shift;
    if(tp == TypeCastling::Long && !board.at(pos).is_empty())
        return false;

    return true;
}

// Возможна ли короткая рокировка pos - позиция короля
bool is_short_castling(const Board& board, const State& state, Coord pos)
{
    Color color = board.at(pos).figure.color;

    

    Offset shift = {0, 1};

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

// Возможно ли взятие на проходе pos - позиция пешки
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

// Возвращает возможные ходы на пустой доске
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

// Возвращает ходы с учетом коллизий реальной доски
// Проверяет может ли пешка идти по диагонали
// любой ход на клетку с чужой фигурой помечен как Break, включая взятие короля;
// ход пешки вперёд не генерируется на занятую клетку, а по диагонали генерируется 
// только при наличии там чужой фигуры 
std::vector<Move> get_with_collisions_moves(const Board& board, Coord c)
{
    Figure figure = board.at(c).figure;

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

// Возращает ходы с логикой
// Опирается на c
std::vector<Move> get_with_logic_moves(const Board& board, const State& state, Coord c)
{
    std::vector<Move> result = {};
    // 1 - Проверка возможности хода по состоянию
    // вдруг сейчас шах и так ходить нельзя. ход который делаем должен 
    // вести к исчезновению шаха

    // Иницаилизация состояния
    // Задаю флаги проверки что бы по нескольку раз не просчитывать условия

    bool check = is_in_check_by_color(board, state.current_move);
    Color play_color = state.current_move;
    Figure figure = board.at(c).figure;


    // Следующий ход, а король соперника остался под шахом.
    if (is_in_check_by_color(board, invert_color(state.current_move)))
        throw InvalidPositionError("opponent king is in check on our turn");

    // Фигура не текущего цвета
    if (figure.type == FigureType::None || figure.color != play_color)
        return {};          // не ошибка, просто нет ходов

    std::vector<Move> raw_move = get_with_collisions_moves(board, c);

    // Обработка рокировки
    if (figure.type == FigureType::King)
    {
        if (is_castling_by_type(board, state, TypeCastling::Long))
        {
            raw_move.push_back(make_move(c, c + shift_king_castling[int(TypeCastling::Long)], MoveKind::LongCastling));
        }
        if (is_castling_by_type(board, state, TypeCastling::Short))
        {
            raw_move.push_back(make_move(c, c + shift_king_castling[int(TypeCastling::Short)], MoveKind::ShortCastling));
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
                new_move.to = c + shift_white_pawn_eat_right*k;
                
            new_move.enpassant = state.en_passant_target;
            new_move.kind = MoveKind::EnPassant;

            raw_move.push_back(new_move);
        }
    }

    for (Move& move : raw_move)
    {
        Board new_board = board;
        BoardManipulator::apply(new_board, move);

        bool new_check = is_in_check_by_color(new_board, play_color);

        // проверяем наличе шаха после хода
        if (new_check) continue;

        result.push_back(move);
    }

    return result;

}

// Проверка пата для цвета state.current_move
// Если короля нет InvalidPositionError
bool is_stalemate(const Board& b, const State& s)
{
    Color c = s.current_move;

    int count = 0;

    for (Cell cell : b.cells())
    {
        if (cell.figure.color != c || cell.is_empty())
            continue;
        
        if (get_with_logic_moves(b, s, cell.coord).size() == 0)
            count++;
        else
            return false;     
    }
    if (count == 0)
        throw InvalidPositionError("not be find no one figure current color");
    return true;
}

// проверка мата для state.current_move
bool is_checkmate(const Board& b, const State& s)
{
    Color curr_color = s.current_move;

    bool check = anon_namespace::is_in_check_by_color(b, curr_color);

    bool stalemate = is_stalemate(b, s);

    if (check && stalemate)
        return true;

    return false;
}

// Проверка ничьи
bool is_draw(const Board& b, const State& s)
{
    if (s.ply_count >= 300)
        return true;

    std::vector<Figure> curr_figures = get_figures_from_board(b);

    for (std::vector<Figure> imp_fig : draw_sets_figure)
    {
        if (is_vector_eq_as_multiset(imp_fig, curr_figures))
            return true;
    }
    return false;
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
    throw MoveNotFoundError("no legal move to this cell");
}

std::vector<Move> get_legal_moves(const Board& board, const State& state, Coord c1)
{
    return anon_namespace::get_with_logic_moves(board, state, c1);
}
    
// Функции анализа позиции

std::vector<MoveStatus> get_move_status(const Board& board, const State& state, Move move)
{

    std::vector<MoveStatus> result = {};

    Board new_board = board;
    State new_state = state;

    StateManipulator::update_state(new_board, new_state, move);
    BoardManipulator::apply(new_board, move);

    

    if (new_state.status == GameStatus::Checkmate)
    {
        result.push_back(MoveStatus::Checkmate);
        return anon_namespace::fill_vector_for_len(result, 2, MoveStatus::None);
    }
    else if (new_state.status == GameStatus::Draw || new_state.status == GameStatus::Stalemate)
    {
        result.push_back(MoveStatus::Draw);
        return anon_namespace::fill_vector_for_len(result, 2, MoveStatus::None);
    }

    if (move.promotion != Figure {})
    {
        switch (move.promotion.type)
        {
            case FigureType::Queen:
                result.push_back(MoveStatus::PQueen);
                break;
            case FigureType::Knight:
                result.push_back(MoveStatus::PKnight);
                break;
            case FigureType::Bishop:
                result.push_back(MoveStatus::PBishop);
                break;
            case FigureType::Rook:
                result.push_back(MoveStatus::PRook);
                break;
            default:
                throw ImposibleTypeFigureError("imposible type figure in promption");
        }
    }

    bool check = anon_namespace::is_in_check_by_color(new_board, new_state.current_move);
    if (check) result.push_back(MoveStatus::Check);
    
    return anon_namespace::fill_vector_for_len(result, 2, MoveStatus::None);
}

GameStatus get_game_status(const Board& board, const State& state)
{
    if (anon_namespace::is_checkmate(board, state))
        return GameStatus::Checkmate;
    if (anon_namespace::is_stalemate(board, state))
        return GameStatus::Stalemate;
    if (anon_namespace::is_draw(board, state))
        return GameStatus::Draw;
    
    return GameStatus::InProgress;
}

Coord get_king_cell(const Board& board, Color color)
{
    return anon_namespace::find_first_figure(board, Figure {FigureType::King, color}).coord;
}

}

