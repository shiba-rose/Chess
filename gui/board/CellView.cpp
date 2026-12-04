#include "board/CellView.h"
#include "theme/Colors.h"

#include <chrono>
#include <iostream>
#include <algorithm>


bool is_occupied(const Figure* figure)
{
        return figure && figure->type != FigureType::None;
}


void CellView::draw_lines() const
{
  if (!Graph_lib::is_visible(origin_, size_, size_))
    return;

  const bool light = (coord_.row + coord_.col) % 2 == 0;
  const Graph_lib::Color base = background_ ? *background_ : (light ? theme::light_color : theme::dark_color);

  // 1. фон клетки
  Graph_lib::fill_rect(origin_, size_, size_, base);

   // 2. Последний ход
    if (flags.last_move)Graph_lib::fill_rect(origin_, size_, size_,
      Graph_lib::mix(theme::last_move_color, base, theme::last_move_mix));

  // 3. выбранная клетка
  if (flags.selected)
    Graph_lib::fill_rect(origin_, size_, size_, Graph_lib::mix(theme::selected_color, base, theme::selected_mix));

  // 4. шах перекрывает выбор
  if (flags.check)
    Graph_lib::fill_rect(origin_, size_, size_, Graph_lib::mix(theme::check_color, base, theme::check_mix));

  // 5. Возможный ход
    if (flags.target)
    {
        const Graph_lib::Point center{origin_.x + size_ / 2, origin_.y + size_ / 2};
        const Graph_lib::Color target = Graph_lib::mix(theme::target_color, base, theme::target_mix);

        if (is_occupied(figure_))
        {
            Graph_lib::fill_circle(center, size_ * 45 / 100, target);
        }

        else
        {
            Graph_lib::fill_circle(center,size_ / 6, target);
        }
    }

  // 6. фигура 
 if (figure_ && images_)
{
    Graph_lib::Image* image = images_->image_for(*figure_);

    if (image)
    {
        auto start = std::chrono::steady_clock::now();

        image->set_position(origin_);
        image->draw();

        auto end = std::chrono::steady_clock::now();

        double ms =
            std::chrono::duration<double, std::milli>(
                end - start).count();

        static double total = 0;
        static double max_time = 0;
        static int count = 0;

        total += ms;
        max_time = std::max(max_time, ms);
        ++count;

        if (count == 100)
        {
            std::cout
                << "Image draw average: " << total / count
                << " ms | Max: " << max_time << " ms\n";

            total = 0;
            max_time = 0;
            count = 0;
        }
    }
}
}