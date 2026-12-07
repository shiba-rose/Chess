
#include "board/ClockView.h"

#include "theme/Colors.h"
#include "theme/Font.h"

using namespace theme::timer;

void ClockView::set_rect(Graph_lib::Point origin, int width, int height)
{
    origin_ = origin;
    width_ = width;
    height_ = height;
}

void ClockView::set_seconds(int seconds)
{
    seconds_ = seconds;
}

void ClockView::set_active(bool active)
{
    active_ = active;
}

void ClockView::draw_lines() const
{
    Graph_lib::Color background_color = active_ ? timer_active_bg : timer_inactive_bg;
    Graph_lib::Color text_color = active_ ? timer_active_text : timer_inactive_text;
    Graph_lib::fill_rect(origin_, width_, height_, background_color);

    int total_seconds = seconds_ < 0 ? 0 : seconds_;
    int minutes = total_seconds / 60;
    int seconds = total_seconds % 60;

    std::string text = std::to_string(minutes) + ":";

    if (seconds < 10)
    {
        text += "0";
    }

    text += std::to_string(seconds);

    int font_size = height_ / 2;

    Graph_lib::Text_metrics metrics = Graph_lib::measure_text(text, timer_font, font_size);

    int x = origin_.x + (width_ - metrics.width) / 2;
    int y = origin_.y + (height_ + metrics.height) / 2 - metrics.descent;

    Graph_lib::draw_text({x, y}, text, timer_font, font_size, text_color);
}
