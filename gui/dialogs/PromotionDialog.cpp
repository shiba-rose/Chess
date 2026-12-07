#include "dialogs/PromotionDialog.h"

#include <algorithm>
#include <cassert>

#include "theme/Colors.h"

namespace
{
    // Порядок сверху вниз: 
    // при росте вниз — ферзь, ладья, слон, конь;
    // при росте вверх — наоборот.
    std::array<Figure, PromotionDialog::choice_count>
    
    make_figures(Color color, bool grow_down)
    {
        std::array<Figure, PromotionDialog::choice_count> figures{{
            Figure{FigureType::Queen, color},
            Figure{FigureType::Rook, color},
            Figure{FigureType::Bishop, color},
            Figure{FigureType::Knight, color}
        }};

        if (!grow_down)
            std::reverse(figures.begin(), figures.end());

        return figures;
    }
}

PromotionDialog::PromotionDialog(Graph_lib::Point position, int cell_size,
    Color color, PieceImages& images,bool grow_down)
    : Graph_lib::DialogWindow{position, cell_size, cell_size * choice_count, "Promotion"},
    cell_size_{cell_size},
    figures_{make_figures(color, grow_down)}
{

    for (int i = 0; i < choice_count; ++i)
    {
        cells_[i].set_cell(Graph_lib::Point{0, i * cell_size_}, cell_size_);
        cells_[i].set_figure(&figures_[i]);
        cells_[i].set_images(&images);
        cells_[i].set_background(theme::cell::promotion_background);

        attach(cells_[i]);
    }
}

void PromotionDialog::on_click(Graph_lib::Point p,
                               Graph_lib::Mouse_button button)
{
    if (button != Graph_lib::Mouse_button::Left)
    {
        return;
    }

    if (p.x < 0 || p.x >= cell_size_ || p.y < 0 || p.y >= cell_size_ * choice_count)
    {
        return;
    }

    selected_figure_ = figures_[p.y / cell_size_].type;

    close();
}