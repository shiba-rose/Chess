#pragma once

#include <array>
#include <optional>

#include "DialogWindow.h"
#include "types.h"
#include "board/CellView.h"
#include "board/PieceImages.h"

class PromotionDialog : public Graph_lib::DialogWindow
{
public:
    static constexpr int choice_count = 4;

    PromotionDialog(
        Graph_lib::Point promotion_cell_position,
        int cell_size,
        Color color,
        PieceImages* images
    );

    std::optional<FigureType> selected_figure() const
    {
        return selected_figure_;
    }

protected:
    void on_click(
        Graph_lib::Point p,
        Graph_lib::Mouse_button button
    ) override;

private:
    static Graph_lib::Point dialog_position(
        Graph_lib::Point promotion_cell_position,
        int cell_size,
        Color color
    );

    static std::array<Figure, choice_count> make_figures(Color color);

    int cell_size_;
    std::array<Figure, choice_count> figures_;
    std::array<CellView, choice_count> cells_;
    std::optional<FigureType> selected_figure_;
};
