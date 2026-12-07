
#pragma once

#include <vector>
#include <string>

#include "Graph.h"
#include "types.h"
#include "board/PieceImages.h"
#include "theme/SizeConstans.h"


class CapturedPiecesView : public Graph_lib::Shape
{
public:
    CapturedPiecesView(const std::vector<Figure>& captured_figures, Color captured_color,
        const std::string& assets_dir);

    void set_layout(Graph_lib::Point origin, int column_width, int piece_size, 
        int height, bool align_bottom);

protected:
    void draw_lines() const override;

private:
    const std::vector<Figure>& captured_figures_;
    Color captured_color_;

    mutable PieceImages images_;

    Graph_lib::Point origin_{0, 0};
    
    int column_width_{theme::captured::column_width};
    int piece_size_{theme::captured::piece_size};
    int height_{theme::captured::height};
    int piece_gap_{theme::captured::piece_column_gap};
    bool align_bottom_{false};
};
