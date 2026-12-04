
#include <array>

#include "Board.h"
#include "errors.h"
#include "types.h"

Board::Board() 
{
    clear();

    std::array<FigureType, 8> back_rank = {
        FigureType::Rook, FigureType::Knight, FigureType::Bishop,
        FigureType::Queen, FigureType::King, FigureType::Bishop,
        FigureType::Knight, FigureType::Rook
    };

    for (int i = 0; i < 8; ++i)
    {
        cells_[i] = Cell{ Figure {back_rank[i], Color::Black}, Board::coord_of(i) };
        cells_[i+8] = Cell{ Figure {FigureType::Pawn, Color::Black}, Board::coord_of(i+8) };
        cells_[i+16] = Cell{ Figure {}, Board::coord_of(i+16) };
        cells_[i+24] = Cell{ Figure {}, Board::coord_of(i+24) };
        cells_[i+32] = Cell{ Figure {}, Board::coord_of(i+32) };
        cells_[i+40] = Cell{ Figure {}, Board::coord_of(i+40) };
        cells_[i+56] = Cell{ Figure {back_rank[i], Color::White}, Board::coord_of(i+56) };
        cells_[i+48] = Cell{ Figure {FigureType::Pawn, Color::White}, Board::coord_of(i + 48) };
    }
}

int Board::index_of(Coord c)
{
    if (!is_inside(c)) throw OutOfBoardError("coord outside board");
    return c.row * 8 + c.col;
}

Coord Board::coord_of(int index)
{
    if (!is_inside(index)) throw OutOfBoardError("coord outside board");
    return Coord {index / 8, index % 8};
}

// true - если внтури, false - если снаружи
bool Board::is_inside(Coord c)
{
    return 0 <= c.row && c.row < 8 && 0 <= c.col && c.col < 8;
}

bool Board::is_inside(int index)
{
    return 0 <= index && index < 64;
}

Cell Board::at(Coord c) const
{
    return cells_[index_of(c)];
}

void Board::delete_figure(Coord c)
{
    cells_[index_of(c)].figure = Figure {};
}

void Board::add_figure(Coord c, Figure figure)
{
    cells_[index_of(c)].figure = figure;
}

void Board::clear()
{
    for (Cell& cell : cells_)
    {
        cell.figure = Figure {};
    }
}

const std::array<Cell, 64>& Board::cells() const
{
    return cells_;
}