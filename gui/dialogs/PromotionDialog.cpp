#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"

#include <stdexcept>

namespace
{
const Graph_lib::Color promotion_background =
    Graph_lib::Color::rgb(255, 255, 255);
}

Graph_lib::Point PromotionDialog::dialog_position(
    Graph_lib::Point promotion_cell_position,
    int cell_size,
    Color color
)
{
    // Белая пешка превращается на верхнем ряду: варианты идут вниз.
    // Чёрная пешка превращается на нижнем ряду: окно сдвигается вверх.
    if (color == Color::Black)
        promotion_cell_position.y -= cell_size * (choice_count - 1);

    return promotion_cell_position;
}

std::array<Figure, PromotionDialog::choice_count>
PromotionDialog::make_figures(Color color)
{
    const Figure queen{FigureType::Queen, color};
    const Figure rook{FigureType::Rook, color};
    const Figure bishop{FigureType::Bishop, color};
    const Figure knight{FigureType::Knight, color};

    if (color == Color::White)
        return {queen, rook, bishop, knight};

    return {knight, bishop, rook, queen};
}

PromotionDialog::PromotionDialog(
    Graph_lib::Point promotion_cell_position,
    int cell_size,
    Color color,
    PieceImages* images
)
    : Graph_lib::DialogWindow{
        dialog_position(promotion_cell_position, cell_size, color),
        cell_size,
        cell_size * choice_count,
        "Promotion"
    },
      cell_size_{cell_size},
      figures_{make_figures(color)}
{
    if (cell_size_ <= 0)
        throw std::invalid_argument{"Invalid cell size"};

    if (!images)
        throw std::invalid_argument{"Piece images pointer is null"};

    for (int i = 0; i < choice_count; ++i)
    {
        cells_[i].set_cell(
            Graph_lib::Point{0, i * cell_size_},
            cell_size_
        );
        cells_[i].set_figure(&figures_[i]);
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
        p.y < 0 || p.y >= cell_size_ * choice_count)
        return;

    const int cell_index = p.y / cell_size_;
    selected_figure_ = figures_[cell_index].type;

    close();
}
