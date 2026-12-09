#include "board/BoardLabels.h"

#include <algorithm>

#include "board/BoardView.h"

#include "theme/Colors.h"
#include "theme/SizeRatios.h"
#include "theme/Font.h"

using namespace theme::cell;

void Board_labels::draw_label(const std::string& text, Graph_lib::Point cell_origin,
    Corner corner, Graph_lib::Color color) const
{
    const int font_size = cell_size_ / font_divisor;
    const int margin = std::max(min_margin, cell_size_ / margin_divisor - margin_shift);

    const Graph_lib::Text_metrics metrics = 
        Graph_lib::measure_text(text, theme::board::label_font, font_size);

    Graph_lib::Point p{0, 0};

    if (corner == Corner::bottom_right)
    {
        p.x = cell_origin.x + cell_size_ - margin - metrics.width;
        p.y = cell_origin.y + cell_size_ - margin - metrics.descent;
    }

    else
    {
        p.x = cell_origin.x + margin;
        p.y = cell_origin.y + margin + metrics.height - metrics.descent;
    }

    Graph_lib::draw_text(p, text, theme::board::label_font, font_size, color);
}

void Board_labels::draw_lines() const
{
    const int last = BoardView::board_size - 1;

    auto label_color = [](Coord c)
    {
        return is_light_square(c) ? dark_color : light_color;
    };

    // Буквы: нижняя строка, правый нижний угол клетки.
    for (int col = 0; col <= last; ++col)
    {
        const Coord c{last, col};
        const Graph_lib::Point p{origin_.x + col * cell_size_, origin_.y + last * cell_size_};
        draw_label(std::string(1, static_cast<char>('a' + col)), p,
                   Corner::bottom_right, label_color(c));
    }

    // Цифры: левый столбец, левый верхний угол клетки.
    for (int row = 0; row <= last; ++row)
    {
        const Coord c{row, 0};
        const Graph_lib::Point p{origin_.x, origin_.y + row * cell_size_};
        draw_label(std::to_string(BoardView::board_size - row), p,
                   Corner::top_left, label_color(c));
    }
}   
