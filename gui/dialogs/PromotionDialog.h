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
    PromotionDialog(
        Graph_lib::Point position,
        int cell_size,
        Color color,
        Piece_images* images,
        bool grow_down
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
    int cell_size_;
    bool grow_down_;

    std::array<Figure, 4> figures_;
    std::array<CellView, 4> cells_;

    std::optional<FigureType> selected_figure_;
};