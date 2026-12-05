#include "board/CellView.h"
#include "theme/Colors.h"
#include "theme/SizeRatios.h"
void CellView::draw_lines() const
{   
    // Фон
    const bool light = is_light_square(coord_);

    const Graph_lib::Color base = background_ ? *background_ 
      : (light ? theme::light_color : theme::dark_color);

    
    Graph_lib::Color cell_color = base;

    if (flags.last_move)
    {
      cell_color = Graph_lib::mix( theme::last_move_color, base, theme::last_move_mix);
    }

    if (flags.selected)
    {
      cell_color = Graph_lib::mix(
        theme::selected_color, base, theme::selected_mix);
    }
    
    if (flags.check)
    {
      cell_color = Graph_lib::mix(theme::check_color, base, theme::check_mix);
    }

    Graph_lib::fill_rect(origin_, size_, size_, cell_color);

    // Маркер возможного хода
    if (flags.target)
    {
      const Graph_lib::Point center{origin_.x + size_ / 2, origin_.y + size_ / 2};

      const Graph_lib::Color target_color =
        Graph_lib::mix(theme::target_color, base, theme::target_mix);

      if (figure_ && figure_->type != FigureType::None)
      {
          Graph_lib::fill_rect(origin_, size_, size_, target_color);
          Graph_lib::fill_circle(center, size_ * theme::capture_marker_radius_percent / 100, cell_color);
      }

      else
      {
        Graph_lib::fill_circle(center, size_ / theme::move_marker_radius_divisor, target_color);
      }
    }

    // Фигура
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