#pragma once

#include <vector>

struct Coord { int row, col; };                // (0,0) = a8 (левый верхний угол), row уменьшается к чёрным

inline bool is_light_square(Coord c)
{
    return (c.row + c.col) % 2 == 0;
}

struct Offset { int drow, dcol; };

inline Coord operator+(Coord a, Offset b) 
{ 
    return Coord{a.row + b.drow, a.col + b.dcol}; 
}

inline Coord& operator+=(Coord& a, Offset b) 
{
    a.row += b.drow;
    a.col += b.dcol;
    return a;
}

inline Offset operator-(Coord a, Coord b) 
{ 
    return Offset{a.row - b.row, a.col - b.col}; 
}

inline Offset operator-(Offset a, Offset b)
{
    return Offset{a.drow - b.drow, a.dcol - b.dcol};
}

inline Offset operator+(Offset a, Offset b)
{
    return Offset{a.drow + b.drow, a.dcol + b.dcol};
}

inline Offset operator*(Offset a, int b)
{
    return Offset{a.drow * b, a.dcol * b};
}

inline bool operator==(const Coord& a, const Coord& b)
{
    return (a.row == b.row) && (a.col == b.col);
}
inline bool operator!=(const Coord& a, const Coord& b)
{
    return !(a == b);
}

enum class Color      { White, Black };
enum class FigureType { None, Pawn, Knight, Bishop, Rook, Queen, King };

inline Color invert_color(Color c) 
{
    return (c == Color::White) ? Color::Black : Color::White;
}

enum class MoveKind 
{
    Turn, Break, EnPassant, ShortCastling, LongCastling
};

// P - Promotion ( превращение )

enum class MoveStatus
{
    Check, Checkmate, Draw, PQueen, PRook, 
    PKnight, PBishop, None
};

struct Figure 
{
    FigureType type  = FigureType::None;
    Color      color = Color::White;           // при None игнорируется
};

inline bool operator==(const Figure& a, const Figure& b)
{
    return (a.color == b.color) && (a.type == b.type);
}

inline bool operator!=(const Figure& a, const Figure& b)
{
    return !(a == b);
}

enum class GameStatus { InProgress, Checkmate, Stalemate, Draw };

enum class Outcome 
{
    // ход ПРИМЕНЁН: доска изменилась, changed_cells заполнен
    Done, Check, Checkmate, Stalemate, Draw,
    // ход НЕ применён: доска не менялась, changed_cells пуст
    NeedPromotion, Impossible
};

struct MoveResult 
{
    Outcome            outcome;
    std::vector<Coord> changed_cells {};
    Coord              check_cell {0, 0};           // осмыслен только при Check: клетка короля под шахом
};

struct MoveRec 
{
    Coord from, to;
    Figure figure;
    MoveKind kind;
    MoveStatus status_1;
    MoveStatus status_2;
};

