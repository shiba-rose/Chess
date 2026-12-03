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

#include "theme/Colors.h"
#include "board/CellView.h"
#include "board/PieceImages.h"


class BoardView;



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

  CellView& cell (Coord c) { return cells_[Board::get_index(c)]; }

  void clear_selection();
  void set_check(std::optional<Coord> coord);
  void set_last_move(Coord from, Coord to);
  void clear_marks();

  Piece_images* piece_images() { return &images_;}
private:
  Graph_lib::Point origin_{0, 0};
  int cell_size_{40};
  std::array<CellView, board_size * board_size> cells_;
  Piece_images images_;
  Board_labels labels_{*this};
  std::optional<Coord> check_cell_;
  std::optional<std::pair<Coord, Coord>> last_move_;
  
};