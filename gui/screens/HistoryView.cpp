
#include "screens/HistoryView.h"

#include <algorithm>

#include "theme/Colors.h"
#include "theme/SizeConstans.h"

using namespace theme;
HistoryView::Layout HistoryView::layout() const
{
    Layout l;

    l.font_size = std::clamp(
        std::min(width_ / history::font_width_divisor,
            height_ / history::font_height_divisor),
        history::minimum_font_size,
        history::maximum_font_size);

    l.padding = l.font_size;
    l.row_height = l.font_size * history::row_height_multiplier;
    l.header_height = l.row_height + l.padding / 2;
    l.image_size = std::min(l.row_height - history::image_vertical_padding,
        history::maximum_image_size);

    return l;
}


int HistoryView::total_rows() const
{
    return static_cast<int>((entries_.size() + 1) / 2);
}


int HistoryView::visible_rows() const
{
    const Layout l = layout();

    return std::max(0,
        (height_ - l.header_height - l.padding) / l.row_height);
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


std::string HistoryView::action_text(const MoveRec& rec)
{
    if (rec.kind == MoveKind::ShortCastling)
    {
        return "O-O";
    }

    if (rec.kind == MoveKind::LongCastling)
    {
        return "O-O-O";
    }

    if (rec.kind == MoveKind::Break || rec.kind == MoveKind::EnPassant)
    {
        return "x";
    }

    return "-";
}


std::string HistoryView::promotion_text(const MoveRec& rec)
{
    switch (rec.status_1)
    {
    case MoveStatus::PQueen:
        return "=Q";

    case MoveStatus::PRook:
        return "=R";

    case MoveStatus::PKnight:
        return "=N";

    case MoveStatus::PBishop:
        return "=B";

    default:
        break;
    }

    switch (rec.status_2)
    {
    case MoveStatus::PQueen:
        return "=Q";

    case MoveStatus::PRook:
        return "=R";

    case MoveStatus::PKnight:
        return "=N";

    case MoveStatus::PBishop:
        return "=B";

    default:
        return "";
    }
}


std::string HistoryView::result_text(const MoveRec& rec)
{
    std::string result;

    const auto append_status = [&result](MoveStatus status)
    {
        switch (status)
        {
        case MoveStatus::Check:
            result += "+";
            break;

        case MoveStatus::Checkmate:
            result += "#";
            break;

        case MoveStatus::Draw:
            result += "½ - ½";
            break;

        default:
            break;
        }
    };

    append_status(rec.status_1);
    append_status(rec.status_2);

    return result;
}


std::string HistoryView::move_text(const MoveRec& rec)
{
    return square_name(rec.from) + " " +
        action_text(rec) + " " +
        square_name(rec.to) + " " +
        promotion_text(rec) + " " +
        result_text(rec);
}


void HistoryView::draw_lines() const
{
    if (width_ <= 0 || height_ <= 0)
    {
        return;
    }

    const Layout l = layout();

    // Фон истории совпадает с фоном игрового окна.
    Graph_lib::fill_rect(
        origin_, width_, height_, theme::game_background_color);

    const Graph_lib::Font font = Graph_lib::Font::helvetica;
    const Graph_lib::Font bold = Graph_lib::Font::helvetica_bold;

    const Graph_lib::Text_metrics ref =
        Graph_lib::measure_text("Ag", font, l.font_size);

    const int text_dy =
        (l.row_height - ref.height) / 2 + ref.height - ref.descent;

    auto put = [&](int x, int y_top, const std::string& text,
        Graph_lib::Font text_font, Graph_lib::Color color)
    {
        if (!text.empty())
        {
            Graph_lib::draw_text(
                {x, y_top + text_dy}, text, text_font, l.font_size, color);
        }
    };

    // Заголовок над историей.
    const std::string header =
        current_move_ == Color::White ? "Ход белых" : "Ход чёрных";

    put(origin_.x + l.padding, origin_.y,
        header, bold, theme::history::header_color);

    // Разделитель под заголовком.
    Graph_lib::fill_rect(
        {origin_.x + l.padding,
            origin_.y + l.header_height - 1},
        width_ - 2 * l.padding,
        history::separator_height,
        theme::history::separator_color);

    const int total = total_rows();
    const int visible = visible_rows();
    const int max_off = max_offset();

    const int offset = std::min(offset_, max_off);
    const int first_row = max_off - offset;
    const int end_row = std::min(total, first_row + visible);

    const int number_x = origin_.x + l.padding;
    const int white_x = origin_.x + history::white_column_percent * width_ / 100;
    const int black_x = origin_.x + history::black_column_percent * width_ / 100;

    images_.set_piece_size(l.image_size);

    for (int row = first_row; row < end_row; ++row)
    {
        const int y_top =
            origin_.y + l.header_height +
            (row - first_row) * l.row_height;

        put(number_x, y_top, std::to_string(row + 1) + ".",
            font, theme::history::number_color);

        for (int side = 0; side < 2; ++side)
        {
            const std::size_t index =
                static_cast<std::size_t>(row) * 2 + side;

            if (index >= entries_.size())
            {
                continue;
            }

            const HistoryEntry& entry = entries_[index];

            const int column_x =
                entry.color == Color::White ? white_x : black_x;

            const bool is_last = index == entries_.size() - 1;

            const Graph_lib::Font text_font = is_last ? bold : font;
            const Graph_lib::Color text_color = is_last
                ? theme::history::last_move_color
                : theme::history::move_color;

            if (entry.time_expired)
            {
                put(column_x, y_top, "time", bold,
                    theme::history::time_color);

                continue;
            }

            if (!entry.move)
            {
                continue;
            }

            const MoveRec& rec = *entry.move;

            Graph_lib::Image* image = images_.image_for(rec.figure);

            int text_x = column_x;

            if (image)
            {
                const int image_y =
                    y_top + (l.row_height - l.image_size) / 2;

                image->set_position({column_x, image_y});
                image->draw();

                text_x += l.image_size + history::image_text_gap;
            }

            put(text_x, y_top, move_text(rec),
                text_font, text_color);
        }
    }

    // Полоса прокрутки справа.
    if (max_off > 0 && visible > 0)
    {
        const int track_y = origin_.y + l.header_height;
        const int track_h = visible * l.row_height;

        const int thumb_h = std::max(
            l.row_height, track_h * visible / total);

        const int thumb_y =
            track_y + (track_h - thumb_h) * first_row / max_off;

        Graph_lib::fill_rect(
            {origin_.x + width_ - history::scrollbar_offset,
                thumb_y},
            history::scrollbar_width,
            thumb_h,
            theme::history::scrollbar_color);
    }
}
