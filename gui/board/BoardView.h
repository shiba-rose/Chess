#pragma once

#include <array>
#include <optional>
#include <string>
#include <vector>

#include "Board.h"
#include "Graph.h"
#include "Point.h"
#include "Window.h"

#include "types.h"

#include "board/BoardLabels.h"
#include "board/CellView.h"
#include "board/PieceImages.h"

class BoardView
{
public:
    static constexpr int board_size = 8;  // клеток по стороне доски

    BoardView(Graph_lib::Window& win, const Board& board, const std::string& assets_dir);

    void set_layout(Graph_lib::Point origin, int cell_size);

    Graph_lib::Point cell_origin(Coord c) const;
    std::optional<Coord> cell_at(Graph_lib::Point p) const;

    int cell_size() const { return cell_size_; }

    CellView& cell(Coord c) { return cells_[Board::index_of(c)]; }

    void clear_selection();
    void set_check(std::optional<Coord> coord);
    void set_last_move(Coord from, Coord to);
    void clear_marks();

    PieceImages& piece_images() { return images_; }

    void select_cell(Coord c, const std::vector<Coord>& legal_moves);

private:
    Graph_lib::Point origin_{0, 0};
    int cell_size_{40};
    std::array<CellView, board_size * board_size> cells_;
    PieceImages images_;
    Board_labels labels_;
};