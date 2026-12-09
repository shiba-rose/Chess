#include <stdexcept>


#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"


int validate_cell_size(int cell_size)
{
    if (cell_size <= 0)
    {
        throw std::invalid_argument{"Invalid cell size"};
    }

    return cell_size;
}


Graph_lib::Point PromotionDialog::dialog_position(Graph_lib::Point cell_position,
    int cell_size, Color color)
{
    if (color == Color::White)
    {
        return cell_position;
    }

    return Graph_lib::Point{cell_position.x, cell_position.y - cell_size * (choice_count - 1)};
}


PromotionDialog::PromotionDialog(Graph_lib::Point cell_position, int cell_size,
    Color color, PieceImages* images)
    : Graph_lib::DialogWindow{dialog_position(cell_position,validate_cell_size(cell_size), color),
        cell_size, cell_size * choice_count, "Promotion"
    },
      cell_size_{cell_size},
      grow_down_{color == Color::White},
      figures_{{
          Figure{FigureType::Queen, color},
          Figure{FigureType::Rook, color},
          Figure{FigureType::Bishop, color},
          Figure{FigureType::Knight, color}
      }}
{
    if (!images)
    {
        throw std::invalid_argument{"Piece images pointer is null"};
    }

    for (int i = 0; i < choice_count; ++i)
    {
        const int figure_index = grow_down_ ? i : choice_count - 1 - i;

        cells_[i].set_coord(Coord{i, 0});

        cells_[i].set_cell(Graph_lib::Point{0, i * cell_size_},cell_size_);

        cells_[i].set_figure(&figures_[figure_index]);
        cells_[i].set_images(images);
        cells_[i].set_background(theme::cell::promotion_background);

        attach(cells_[i]);
    }
}


void PromotionDialog::on_click(Graph_lib::Point p, Graph_lib::Mouse_button button)
{
    if (button != Graph_lib::Mouse_button::Left)
    {
        return;
    }

    if (p.x < 0 || p.x >= cell_size_ || p.y < 0 || p.y >= cell_size_ * choice_count)
    {
        return;
    }

    const int cell_index = p.y / cell_size_;

    const int figure_index = grow_down_ ? cell_index : choice_count - 1 - cell_index;

    selected_figure_ = figures_[figure_index].type;

    close();
}
