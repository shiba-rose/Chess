#include "board/BoardView.h"


void BoardView::set_layout(Graph_lib::Point origin, int cell_size)
{
    origin_ = origin;
    cell_size_ = cell_size;

    for (Cell& c : cells_)
        c.set_rect(cell_origin(c.coord()), cell_size_);

    images_.set_cell_size(cell_size);
    
}



Graph_lib::Point BoardView::cell_origin(Coord c) const
{
    int x {origin_.x + c.col * cell_size_};
    int y {origin_.y + c.row * cell_size_};
    return Graph_lib::Point(x,y);
}

std::optional<Coord> BoardView::cell_at(Graph_lib::Point p) const
{
    int dx = p.x - origin_.x;
    int dy = p.y - origin_.y;

    if (dx < 0 || dy < 0 ||
        dx >= board_size * cell_size_ ||
        dy >= board_size * cell_size_)
        return std::nullopt;

    int col = dx / cell_size_;
    int row = dy / cell_size_;

    return Coord{row, col};
}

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
        cells_[i].set_figure(&board.cells()[i]);
        cells_[i].set_images(&images_);
        win.attach(cells_[i]);
    } 
    win.attach(labels_);
}

/*void Board_squares::draw_lines() const
{
    for (int row = 0; row < 8; ++row)
{
        for (int col = 0; col < 8; ++col)
        {
            if ((row + col) % 2 == 0)
                fl_color(light_color.as_int());

            else
                fl_color(dark_color.as_int());

            auto p = view_.cell_origin(Coord{row, col});

            fl_rectf(p.x, p.y,
                view_.cell_size(),
                view_.cell_size());
        }
    }
}
*/
/*Board_pieces::Board_pieces(
    const BoardView& view,
    const Board& board,
    const std::string& assets_dir
)
    : view_{view}, board_{board}
{
    const char* colors[] = {"w", "b"};
    const char* figures[] = {"P", "N", "B", "R", "Q", "K"};

    for (const char* color : colors) {
        for (const char* figure : figures) {
            std::string path = assets_dir + "/" + color + figure + ".svg";

            images_.push_back(
                new Graph_lib::Image{Graph_lib::Point{0, 0}, path}
            );
        }
    }
}


void Board_pieces::set_cell_size(int cell_size)
{
    for (int i = 0; i < 12; ++i)
        images_[i].set_size(cell_size, cell_size);
}


int Board_pieces::index_of(Figure f)
{
    if (f.is_empty()) return -1;

    int type = static_cast<int>(f.type) - 1;

    if (f.color == Color::White) return type;

    return 6 + type;
}


void Board_pieces::draw_lines() const
{
    for (int i = 0; i < 64; ++i) {
        Coord c = Board::coord_of(i);
        Figure f = board_.at(c);

        if (f.is_empty()) continue;

        int image_index = index_of(f);

        images_[image_index].set_position(view_.cell_origin(c));
        images_[image_index].draw();
    }
}
*/
void Board_labels::draw_lines() const
{
    const int size = view_.cell_size();
    const int margin = size / 25 - 2;

    const Graph_lib::Font font = Graph_lib::Font::helvetica_bold;
    const int font_size = size / 5;

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            if (row != 7 && col != 0)
                continue;

            Graph_lib::Color color =
                (row + col) % 2 ? light_color : dark_color;

            Graph_lib::Point p = view_.cell_origin(Coord{row, col});

            if (row == 7)
            {
                char letter = 'a' + col;
                std::string text{letter};

                Graph_lib::Text_metrics metrics =
                    Graph_lib::measure_text(text, font, font_size);

                int x = p.x + size - margin - metrics.width;
                int y = p.y + size - margin - metrics.descent;

                Graph_lib::draw_text(
                    {x, y}, text, font, font_size, color);
            }

            if (col == 0)
            {
                std::string text = std::to_string(8 - row);

                Graph_lib::Text_metrics metrics =
                    Graph_lib::measure_text(text, font, font_size);

                int x = p.x + margin;
                int y = p.y + margin + metrics.height - metrics.descent;

                Graph_lib::draw_text(
                    {x, y}, text, font, font_size, color);
            }
        }
    }
}

void BoardView::clear_selection()
{
    for (Cell& c : cells_)
    {
        c.flags.selected = false;
        c.flags.target = false;
    }
}

void BoardView::set_check(std::optional<Coord> coord)
{
    if (check_cell_)
        cell(*check_cell_).flags.check = false;

    check_cell_ = coord;

    if (check_cell_)
        cell(*check_cell_).flags.check = true;
}

void BoardView::set_last_move(Coord from, Coord to)
{
    if (last_move_)
    {
        cell(last_move_->first).flags.last_move = false;
        cell(last_move_->second).flags.last_move = false;
    }

    last_move_ = std::make_pair(from, to);

    cell(from).flags.last_move = true;
    cell(to).flags.last_move = true;
}

void BoardView::clear_marks()
{
    for (Cell& c : cells_)
    {
        c.flags.selected = false;
        c.flags.target = false;
        c.flags.check = false;
        c.flags.last_move = false;
    }

    check_cell_.reset();
    last_move_.reset();
}