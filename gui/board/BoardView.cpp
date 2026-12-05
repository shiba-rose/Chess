#include "board/BoardView.h"

BoardView::BoardView(
    Graph_lib::Window& win,
    const Board& board,
    const std::string& assets_dir
)
    : images_{assets_dir}
{
    for (int i = 0; i < board_size * board_size; ++i)
    {
        cells_[i].set_coord(Board::coord_of(i));
        cells_[i].set_figure(&board.cells()[i].figure);
        cells_[i].set_images(&images_);
        win.attach(cells_[i]);
    }

    win.attach(labels_);
}

void BoardView::set_layout(Graph_lib::Point origin, int cell_size)
{
    origin_ = origin;
    cell_size_ = cell_size;

    for (CellView& cell_view : cells_)
        cell_view.set_cell(cell_origin(cell_view.coord()), cell_size_);

    images_.set_piece_size(cell_size);
    labels_.set_layout(origin, cell_size);
}

Graph_lib::Point BoardView::cell_origin(Coord c) const
{
    return Graph_lib::Point{
        origin_.x + c.col * cell_size_,
        origin_.y + c.row * cell_size_
    };
}

std::optional<Coord> BoardView::cell_at(Graph_lib::Point p) const
{
    const int dx = p.x - origin_.x;
    const int dy = p.y - origin_.y;

    if (dx < 0 || dy < 0 ||
        dx >= board_size * cell_size_ ||
        dy >= board_size * cell_size_)
        return std::nullopt;

    return Coord{dy / cell_size_, dx / cell_size_};
}

void BoardView::select_cell(
    Coord selected,
    const std::vector<Coord>& targets
)
{
    clear_selection();
    cell(selected).flags.selected = true;

    for (Coord target : targets)
        cell(target).flags.target = true;
}

void BoardView::clear_selection()
{
    for (CellView& cell_view : cells_)
    {
        cell_view.flags.selected = false;
        cell_view.flags.target = false;
    }
}

void BoardView::set_check(std::optional<Coord> coord)
{
    for (CellView& cell_view : cells_)
        cell_view.flags.check = false;

    if (coord)
        cell(*coord).flags.check = true;
}

void BoardView::set_last_move(Coord from, Coord to)
{
    for (CellView& cell_view : cells_)
        cell_view.flags.last_move = false;

    cell(from).flags.last_move = true;
    cell(to).flags.last_move = true;
}

void BoardView::clear_marks()
{
    clear_selection();

    for (CellView& cell_view : cells_)
    {
        cell_view.flags.check = false;
        cell_view.flags.last_move = false;
    }
}
