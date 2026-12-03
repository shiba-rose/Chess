#pragma once
#include <optional>

#include "Graph.h"
#include "Point.h"

#include "types.h"

#include "board/PieceImages.h"



class CellView : public Graph_lib::Shape
{
public:
  struct Flags
  {
    bool selected = false;
    bool target = false;
    bool check = false;
    bool last_move = false;
  };

  CellView() = default;

  void set_coord (Coord c) { coord_ = c; }

  Coord coord () const { return coord_; }

  void set_rect (Graph_lib::Point origin, int size)
  {
    origin_ = origin;
    size_ = size;
  }

  void set_figure (const Figure* figure) { figure_ = figure; }

  void set_images (Piece_images* images) { images_ = images; }

  Flags flags;
  void set_background(Graph_lib::Color color) { background_ = color;}

void clear_background(){ background_.reset();}

protected:
  void draw_lines () const override;

private:
  Coord coord_{0, 0};
  Graph_lib::Point origin_{0, 0};
  int size_{40};  
  const Figure* figure_ = nullptr;
  Piece_images* images_ = nullptr;
  std::optional<Graph_lib::Color> background_;
};