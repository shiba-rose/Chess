#include "dialogs/PromotionDialog.h"

#include <stdexcept>

namespace
{
    const Graph_lib::Color promotion_background =
        Graph_lib::Color::rgb(255, 255, 255);
}

PromotionDialog::PromotionDialog(
    Graph_lib::Point position,
    int cell_size,
    Color color,
    Piece_images* images,
    bool grow_down
)
    : Graph_lib::DialogWindow{
        position,
        cell_size,
        cell_size * 4,
        "Promotion"
    },
      cell_size_{cell_size},
      grow_down_{grow_down},
      figures_{{
          Figure{FigureType::Queen, color},
          Figure{FigureType::Rook, color},
          Figure{FigureType::Bishop, color},
          Figure{FigureType::Knight, color}
      }}
{
    if (cell_size <= 0)
        throw std::invalid_argument{"Invalid cell size"};

    if (!images)
        throw std::invalid_argument{"Piece images pointer is null"};

    for (int i = 0; i < 4; ++i)
    {
        const int figure_index = grow_down_ ? i : 3 - i;

        cells_[i].set_coord(Coord{i, 0});
        cells_[i].set_rect(
            Graph_lib::Point{0, i * cell_size_},
            cell_size_
        );

        cells_[i].set_figure(&figures_[figure_index]);
        cells_[i].set_images(images);
        cells_[i].set_background(promotion_background);

        attach(cells_[i]);
    }
}

void PromotionDialog::on_click(
    Graph_lib::Point p,
    Graph_lib::Mouse_button button
)
{
    if (button != Graph_lib::Mouse_button::Left)
        return;

    if (p.x < 0 || p.x >= cell_size_ ||
        p.y < 0 || p.y >= cell_size_ * 4)
        return;

    const int cell_index = p.y / cell_size_;

    const int figure_index = grow_down_
        ? cell_index
        : 3 - cell_index;

    selected_figure_ = figures_[figure_index].type;

    close();
}