
#include <vector>
#include <algorithm>
#include <iostream>

#include "Game.h"
#include "types.h"
#include "errors.h"
#include "Analyzer.h"
#include "BoardManipulator.h"

Game::Game(const Board& board, const State& state)
{
    board_ = board;
    state_ = state;
}

const Board& Game::board() const 
{
    return board_;
}

const State& Game::state() const 
{
    return state_;
}

const History& Game::history() const
{
    return history_;
}

MoveResult Game::try_move(
    Coord from, Coord to, 
    FigureType promotion
)
{
    // проверка выхода за границы
    if (Board::is_inside(from) || Board::is_inside(to))
        throw OutOfBoardError("'from' or 'to' out of board");
    // превращение в невозможную фигуру
    if (promotion == FigureType::King || promotion == FigureType::Pawn)
        throw ImposibleTypeFigureError("imposible type figure for promption");
    // игра уже окончена
    if (state_.status != GameStatus::InProgress)
        throw GameStatusError("game is end nearly");
    // проверка наличия фиугры
    if (board_.at(from).is_empty())
        throw FigureNotFoundError("from is empty");
    // Проверка на то что превращается именно пешка
    if (promotion != FigureType::None && board_.at(from).figure.type != FigureType::Pawn)
        throw ImposibleTypeFigureError("moved figure can't transformation");
    // Проверка можеть ли эта пешка превратиться по позиции ( стоит на пред последнем ряду )
    if (promotion != FigureType::None && ((state_.current_move == Color::White) ? to.row == 0 : to.row == 7 ))
        throw InvalidPositionError("pawn on this row can't transformation");

    std::vector<Coord> legal_moves = {};
    Move correct_move = {};

    try
    {
        legal_moves = legal_moves_from(from);
        correct_move = Analyzer::get_correct_move(board_, state_, to, from);
    }
    catch (const MoveNotFoundError&)
    {
        return MoveResult {Outcome::Impossible};
    }
    catch (const std::runtime_error& e)
    {
        std::cerr << e.what();
        return MoveResult {Outcome::Impossible};
    }
    catch (...)
    {
        std::cerr << "undefined error";
        return MoveResult {Outcome::Impossible};
    }

    // добавляем promption
    if (promotion != FigureType::None)
    {
        correct_move.promotion = Figure {promotion, state_.current_move};
        Board old_board = board_;
        BoardManipulator::apply(board_, correct_move);
        StateManipulator::update_state(old_board, state_, correct_move);

        std::vector<Coord> changed_cells = BoardManipulator::get_changed_cells(old_board, board_);

        if (state_.status == GameStatus::Checkmate)
            return MoveResult {Outcome::Checkmate, changed_cells};
        else if (state_.status == GameStatus::Stalemate)
            return MoveResult {Outcome::Stalemate, changed_cells};
        else if (state_.status == GameStatus::Draw)
            return MoveResult {Outcome::Draw, changed_cells};
        
    }   

}

std::vector<Coord> Game::legal_moves_from(Coord from) const
{
    std::vector<Move> moves = Analyzer::get_legal_moves(board_, state_, from);
    std::vector<Coord> result = {};

    for (Move move : moves)
    {
        result.push_back(move.to);
    }

    return result;
}
