#include "Cell.h"
#include "Colors.h"

void Cell::draw_lines() const
{
  const bool light = (coord_.row + coord_.col) % 2 == 0;
  const Graph_lib::Color base = light ? light_color : dark_color;

  // 1. фон клетки
  Graph_lib::fill_rect(origin_, size_, size_, base);

  // 2. вся клетка выбранной фигуры
  if (flags.selected)
    Graph_lib::fill_rect(origin_, size_, size_, Graph_lib::mix(selected_color, base, 0.6));

  // 3. шах перекрывает выбор
  if (flags.check)
    Graph_lib::fill_rect(origin_, size_, size_, Graph_lib::mix(check_color, base, 0.6));

  // 4. круг возможного хода
  if (flags.target)
  {
    const Graph_lib::Point center{origin_.x + size_ / 2, origin_.y + size_ / 2};
    Graph_lib::fill_circle(center, size_ / 6, target_color);
  }

  // 5. фигура 
  if (figure_ && images_)
  {
    Graph_lib::Image* image = images_->image_for(*figure_);
    if (image)
    {
      image->set_position(origin_);
      image->draw();
    }
  }
}