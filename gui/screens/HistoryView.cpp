#include "screens/HistoryView.h"
#include "theme/Colors.h"

#include <algorithm>


HistoryView::Layout HistoryView::layout() const
{
    Layout l;
    l.font_size = std::clamp(std::min(width_ / 12, height_ / 28), 12, 20);
    l.padding = l.font_size;
    l.row_height = l.font_size * 2;
    l.header_height = l.row_height + l.padding / 2;
    return l;
}

int HistoryView::total_rows() const
{
    return static_cast<int>((moves_.size() + 1) / 2);
}

int HistoryView::visible_rows() const
{
    const Layout l = layout();
    return std::max(0, (height_ - l.header_height - l.padding) / l.row_height);
}

int HistoryView::max_offset() const
{
    return std::max(0, total_rows() - visible_rows());
}

bool HistoryView::contains(Graph_lib::Point p) const
{
    return p.x >= origin_.x && p.x < origin_.x + width_ &&
           p.y >= origin_.y && p.y < origin_.y + height_;
}

void HistoryView::scroll(int rows)
{
    offset_ = std::clamp(offset_ - rows, 0, max_offset());
}

std::string HistoryView::square_name(Coord c)
{
    std::string name;
    name += static_cast<char>('a' + c.col);
    name += static_cast<char>('8' - c.row);
    return name;
}

std::string HistoryView::status_text(MoveStatus s)
{
    switch (s)
    {
    case MoveStatus::PQueen:    return "=Q";
    case MoveStatus::PRook:     return "=R";
    case MoveStatus::PKnight:   return "=N";
    case MoveStatus::PBishop:   return "=B";
    case MoveStatus::Check:     return "+";
    case MoveStatus::Checkmate: return "#";
    case MoveStatus::Draw:      return " ½ - ½";
    case MoveStatus::None:      return "";
    }

    return "";
}

std::string HistoryView::move_text(const MoveRec& rec)
{
    std::string text;

    if (rec.kind == MoveKind::ShortCastling)
        text = "O-O";
    else if (rec.kind == MoveKind::LongCastling)
        text = "O-O-O";
    else
    {
        const bool capture =
            rec.kind == MoveKind::Break || rec.kind == MoveKind::EnPassant;

        text = square_name(rec.from) + (capture ? "x" : "-") + square_name(rec.to);
    }

    text += status_text(rec.status_1);
    text += status_text(rec.status_2);

    return text;
}

void HistoryView::draw_lines() const
{
    // Фон панели
    Graph_lib::fill_rect(origin_, width_, height_, theme::background_color);

    const Layout l = layout();

    const Graph_lib::Font font = Graph_lib::Font::helvetica;
    const Graph_lib::Font bold = Graph_lib::Font::helvetica_bold;

    // Положение текста внутри строки по вертикали (y в draw_text — базовая линия)
    const Graph_lib::Text_metrics ref = Graph_lib::measure_text("Ag", font, l.font_size);
    const int text_dy = (l.row_height - ref.height) / 2 + ref.height - ref.descent;

    auto put = [&](int x, int y_top, const std::string& s,
                   Graph_lib::Font f, Graph_lib::Color c)
    {
        Graph_lib::draw_text({x, y_top + text_dy}, s, f, l.font_size, c);
    };

    // Заголовок и линия под ним
    put(origin_.x + l.padding, origin_.y, "Moves", bold, theme::accent_color);

    Graph_lib::fill_rect(
        {origin_.x + l.padding, origin_.y + l.header_height - 1},
        width_ - 2 * l.padding, 1, theme::subtitle_color);

    // Какие строки (пары ходов) показывать
    const int total = total_rows();
    const int visible = visible_rows();
    const int max_off = max_offset();
    const int offset = std::min(offset_, max_off);   // окно могли уменьшить после прокрутки
    const int first_row = max_off - offset;
    const int end_row = std::min(total, first_row + visible);

    const int number_x = origin_.x + l.padding;
    const int white_x = origin_.x + width_ * 20 / 100;
    const int black_x = origin_.x + width_ * 58 / 100;

    const std::size_t last_index = moves_.size() - 1;   // при пустом списке цикл не выполнится

    for (int row = first_row; row < end_row; ++row)
    {
        const int y_top = origin_.y + l.header_height + (row - first_row) * l.row_height;

        put(number_x, y_top, std::to_string(row + 1) + ".", font, theme::subtitle_color);

        for (int side = 0; side < 2; ++side)
        {
            const std::size_t index = static_cast<std::size_t>(row) * 2 + side;

            if (index >= moves_.size())
                break;

            const bool is_last = index == last_index;

            put(side == 0 ? white_x : black_x,
                y_top,
                move_text(moves_[index]),
                is_last ? bold : font,
                is_last ? theme::accent_color : theme::text_color);
        }
    }

    // Полоса прокрутки справа, если список не помещается
    if (max_off > 0 && visible > 0)
    {
        const int track_y = origin_.y + l.header_height;
        const int track_h = visible * l.row_height;
        const int thumb_h = std::max(l.row_height, track_h * visible / total);
        const int thumb_y = track_y + (track_h - thumb_h) * first_row / max_off;

        Graph_lib::fill_rect(
            {origin_.x + width_ - 6, thumb_y}, 3, thumb_h, theme::subtitle_color);
    }
}