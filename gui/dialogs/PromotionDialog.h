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
    PromotionDialog(Graph_lib::Point position, int cell_size, Color color,PieceImages* images);

    std::optional<FigureType> selected_figure() const
    {
        return selected_figure_;
    }

protected:
    void on_click(Graph_lib::Point p, Graph_lib::Mouse_button button) override;

private:
    static constexpr int choice_count = 4;

    int cell_size_;
    bool grow_down_;

    std::array<Figure, 4> figures_;
    std::array<CellView, 4> cells_;

    std::optional<FigureType> selected_figure_;

    static Graph_lib::Point dialog_position(Graph_lib::Point cell_position,
         int cell_size, Color color);
};