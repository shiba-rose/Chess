#pragma once

#include <array>

#include "types.h"

class Cell 
{
public:
    Figure figure = Figure {};
    Coord coord;
    inline bool is_empty() const { return figure.type == FigureType::None; };
};

inline bool operator==(const Cell& a, const Cell& b)
{
    return a.coord == b.coord;
}

class Board
{
public:
    Board();                                      // начальная расстановка
    Cell at(Coord c) const;
    void add_figure(Coord c, Figure f);           // заменяет, если клетка занята
    void delete_figure(Coord c);
    void clear();
    const std::array<Cell, 64>& cells() const;

    static bool  is_inside(Coord c);
    static bool  is_inside(int index);
    static Coord coord_of(int index);
    static int index_of(Coord coord);
private:
    
    std::array<Cell, 64> cells_;
};

