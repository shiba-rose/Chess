#pragma once

#include <optional>

#include "Graph.h"
#include "Point.h"

#include "types.h"

#include "board/PieceImages.h"

struct Flags
{
    bool selected = false;
    bool target = false;
    bool check = false;
    bool last_move = false;
};

inline const int capture_marker_radius_percent = 45;
inline const int move_marker_radius_divisor = 6;
class CellView : public Graph_lib::Shape
{
public:
    Flags flags;

    CellView() = default;

    void set_coord (Coord c) { coord_ = c; }

    Coord coord () const { return coord_; }

    void set_cell (Graph_lib::Point origin, int size)
    {
      origin_ = origin;
      size_ = size;
    }

    void set_figure (const Figure* figure) { figure_ = figure; }

    void set_images (PieceImages* images) { images_ = images; }

    void set_background(Graph_lib::Color color) { background_ = color;}

protected:
    void draw_lines () const override;

private:
    Coord coord_{0, 0};
    Graph_lib::Point origin_{0, 0};
    int size_{40};  

    const Figure* figure_ = nullptr;
    PieceImages* images_ = nullptr;

    std::optional<Graph_lib::Color> background_;
  };