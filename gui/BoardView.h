#pragma once

#include <optional>
#include <string>
#include <array>
#include <utility>

#include "Board.h"
#include "Graph.h"
#include "Point.h"
#include "Window.h"
#include "types.h"
#include "Colors.h"
#include "CellView.h"
#include "Piece_images.h"


class BoardView;

/*class Board_squares : public Graph_lib::Shape
{
public:
  explicit Board_squares(const BoardView& view) : view_{view} {}

protected:
  void draw_lines () const override;

private:
  const BoardView& view_;
};*/

/*class Board_pieces : public Graph_lib::Shape
{
public:
  Board_pieces(const BoardView& view, const Board& board, const std::string& assets_dir);

  void set_cell_size (int cell_size);

protected:
  void draw_lines () const override;

private:
  static int index_of (Figure f);

  const BoardView& view_;
  const Board& board_;
  mutable Graph_lib::Vector_ref<Graph_lib::Image> images_;
};*/

class Board_labels : public Graph_lib::Shape
{
public:
  explicit Board_labels(const BoardView& view) : view_{view} {}

  
protected:
  void draw_lines () const override;

private:
  const BoardView& view_;
};

class BoardView
{
public:
  static constexpr int board_size = 8;
  

  BoardView(Graph_lib::Window& win, const Board& board, const std::string& assets_dir);

  void set_layout (Graph_lib::Point origin, int cell_size);

  Graph_lib::Point cell_origin (Coord c) const;
  std::optional<Coord> cell_at (Graph_lib::Point p) const;

  int cell_size () const { return cell_size_; }

  Cell& cell (Coord c) { return cells_[Board::get_index(c)]; }

  void clear_selection();
  void set_check(std::optional<Coord> coord);
  void set_last_move(Coord from, Coord to);
  void clear_marks();

  Piece_images* piece_images() { return &images_;}
private:
  Graph_lib::Point origin_{0, 0};
  int cell_size_{40};
  std::array<Cell, board_size * board_size> cells_;
  Piece_images images_;
  Board_labels labels_{*this};
  std::optional<Coord> check_cell_;
  std::optional<std::pair<Coord, Coord>> last_move_;
  
};