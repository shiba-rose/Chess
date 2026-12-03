
#include "types.h"
#include "move.h"
#include "BoardManipulator.h"
#include "Board.h"

#include <array>

namespace 
{

void promtion(Board& board, Coord to, Figure prompt)
{
    if (prompt.type != FigureType::None)
        board.add_figure(to, prompt);
}

void simple_move(Board& board, Coord from, Coord to, Figure figure = {})
{
    Figure moved_figure = board.at(from).figure;

    board.delete_figure(from);
    board.add_figure(to, moved_figure);
    promtion(board, to, figure);
}

void enpassant(Board& board, Coord from, Coord to, Coord enpass)
{
    Figure moved_figure = board.at(from).figure;
    board.delete_figure(from);
    board.add_figure(to, moved_figure);
    board.delete_figure(enpass);
}

void short_castling(Board& board, Coord from, Coord to)
{
    // Смещение ладьи
    simple_move(board, {from.row,7}, {from.row, 5});
    // Смещение короля
    simple_move(board, from, to);
}

void long_castling(Board& board, Coord from, Coord to)
{
    // Смещение ладьи 
    simple_move(board, {from.row, 0}, {from.row, 3});
    // Смещение короля
    simple_move(board, from, to);
}

}

namespace BoardManipulator
{

void apply(Board& board, const Move& move)
{
    switch (move.kind)
    {
        case MoveKind::Turn: case MoveKind::Break: 
            simple_move(board, move.from, move.to, move.promotion);
            break;
        case MoveKind::EnPassant:
            enpassant(board, move.from, move.to, move.enpassant);
            break;
        case MoveKind::ShortCastling:
            short_castling(board, move.from, move.to);
            break;
        case MoveKind::LongCastling:
            long_castling(board, move.from, move.to);
            break;
    }
}

std::vector<Coord> get_changed_cells(const Board& b1, const Board& b2)
{
    std::vector<Coord> result = {};
    const std::array<Cell, 64>& c1 = b1.cells();
    const std::array<Cell, 64>& c2 = b2.cells();
    for (int i = 0;i<64;++i)
    {
        if (
            c1[i].coord == c2[i].coord && 
            c1[i].figure == c2[i].figure
        ) 
            continue;
        result.push_back(Board::coord_of(i));
    }
    return result;
}

}

