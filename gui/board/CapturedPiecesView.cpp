
#include <algorithm>

#include "board/CapturedPiecesView.h"
#include "theme/SizeConstans.h"
#include "board/CapturedPiecesView.h"

using namespace theme::captured;


CapturedPiecesView::CapturedPiecesView(const std::vector<Figure>& captured_figures,
    Color captured_color, const std::string& assets_dir)
    : captured_figures_{captured_figures},
      captured_color_{captured_color},
      images_{assets_dir}
{}


void CapturedPiecesView::set_layout(Graph_lib::Point origin, int column_width, 
    int piece_size, int height, bool align_bottom)
{
    origin_ = origin;
    column_width_ = column_width;
    piece_size_ = piece_size;
    height_ = height;
    align_bottom_ = align_bottom;

    images_.set_piece_size(piece_size_);
}


void CapturedPiecesView::draw_lines() const
{
    const int step = piece_size_ + piece_gap_;

    if (step <= 0 || height_ <= 0)
    {
        return;
    }

    const int max_pieces = (height_ + piece_gap_) / step;

    const int x = origin_.x + (column_width_ - piece_size_) / 2;

    int index = 0;

    for (const Figure& figure : captured_figures_)
    {
        if (figure.color != captured_color_)
        {
            continue;
        }

        if (index >= max_pieces)
        {
            break;
        }

        int y = origin_.y + index * step;

        if (align_bottom_)
        {
            y = origin_.y + height_ - piece_size_ - index * step;
        }

        Graph_lib::Image* image = images_.image_for(figure);

        if (image)
        {
            image->set_position({x, y});
            image->draw();
        }

        ++index;
    }
}
