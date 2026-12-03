#include "State.h"
#include "Board.h"
#include "Analyzer.h"
#include "types.h"
#include "BoardManipulator.h"

#include <cstdlib>

namespace StateManipulator
{

// board - доска до применения хода
// Осталось обновить State
void update_state(const Board& old_board, State& state, Move move)
{

    Board board = old_board;
    BoardManipulator::apply(board, move);

    state.ply_count += 1;

    Figure move_figure = board.at(move.to).figure;

    if (!state.white_rook_a_moved)
    {
        state.white_rook_a_moved = (board.at({7, 0}).figure != Figure {FigureType::Rook, Color::White});
    }
    if (!state.white_rook_h_moved)
    {
        state.white_rook_h_moved = (board.at({7, 7}).figure != Figure {FigureType::Rook, Color::White});
    }
    if (!state.black_rook_a_moved)
    {
        state.black_rook_a_moved = (board.at({0, 0}).figure != Figure {FigureType::Rook, Color::Black});
    }
    if (!state.black_rook_h_moved)
    {
        state.black_rook_h_moved = (board.at({0, 7}).figure != Figure {FigureType::Rook, Color::Black});
    }
    if (!state.white_king_moved)
    {
        state.white_king_moved = (board.at({7, 4}).figure != Figure {FigureType::King, Color::White});
    }
    if (!state.black_king_moved)
    {
        state.black_king_moved = (board.at({0, 4}).figure != Figure {FigureType::King, Color::Black});
    }

    if (move.kind == MoveKind::Break)
    {
        state.captured_figures.push_back(old_board.at(move.to).figure);
    }
    else if (move.kind == MoveKind::EnPassant)
    {
        state.captured_figures.push_back(old_board.at(move.enpassant).figure);
    }

    if (state.en_passant_target != Coord {-1, -1})
    {
        state.en_passant_target = Coord {-1, -1};
    }

    if (move_figure.type == FigureType::Pawn && std::abs((move.to - move.from).drow) == 2)
    {
        state.en_passant_target = move.to;
    }

    state.current_move = invert_color(state.current_move);

    state.status = Analyzer::get_game_status(board, state);
}

}