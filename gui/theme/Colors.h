#pragma once

#include "Graph.h"
namespace theme
{
namespace cell{
// Цвета для клеток шахматной доски 
inline const Graph_lib::Color light_color = Graph_lib::Color::rgb(240, 217, 181);
inline const Graph_lib::Color dark_color = Graph_lib::Color::rgb(181, 136, 99);
inline const Graph_lib::Color promotion_background = Graph_lib::Color::rgb(255, 255, 255);

// Цвета для выделения клеток
inline const Graph_lib::Color selected_color = Graph_lib::Color::rgb(246, 246, 105);
inline const Graph_lib::Color last_move_color = Graph_lib::Color::rgb(246, 246, 105);
inline const Graph_lib::Color target_color = Graph_lib::Color::rgb(0, 0, 0);    
inline const Graph_lib::Color check_color = Graph_lib::Color::rgb(255, 0, 0);
}

// Цвета для элементов интерфейса
inline const Graph_lib::Color background_color = Graph_lib::Color::rgb(24, 30, 42);
inline const Graph_lib::Color accent_color = Graph_lib::Color::rgb(190, 155, 95);
inline const Graph_lib::Color text_color = Graph_lib::Color::rgb(235, 235, 235);
inline const Graph_lib::Color subtitle_color = Graph_lib::Color::rgb(165, 175, 190);
inline const Graph_lib::Color game_background_color = Graph_lib::Color::rgb(231, 231, 226);

namespace game_window
{
inline const Graph_lib::Color back_button_color = Graph_lib::Color::rgb(24, 30, 42); 
inline const Graph_lib::Color game_background_color = Graph_lib::Color::rgb(231, 231, 226);  
}

namespace timer
{
inline const Graph_lib::Color timer_inactive_bg = Graph_lib::Color::rgb(220, 220, 214);
inline const Graph_lib::Color timer_inactive_text = Graph_lib::Color::rgb(120, 120, 114);
inline const Graph_lib::Color timer_active_bg = Graph_lib::Color::rgb(38, 36, 33);
inline const Graph_lib::Color timer_active_text = Graph_lib::Color::rgb(250, 250, 247);
}
namespace main_menu
{
//Цвет фона main_menu
inline const Graph_lib::Color background_color = Graph_lib::Color::rgb(24, 30, 42);

// Цве для кнопок main_menu
inline const Graph_lib::Color button_primary_color = Graph_lib::Color::rgb(190, 155, 95);
inline const Graph_lib::Color button_primary_pressed = Graph_lib::Color::rgb(155, 120, 65);
inline const Graph_lib::Color button_primary_text = Graph_lib::Color::rgb(24, 30, 42);
inline const Graph_lib::Color button_secondary_color = Graph_lib::Color::rgb(48, 59, 78);
inline const Graph_lib::Color button_secondary_pressed = Graph_lib::Color::rgb(65, 78, 98);
inline const Graph_lib::Color button_secondary_text = Graph_lib::Color::rgb(235, 235, 235);

// Цвет других частей main_menu
inline const Graph_lib::Color line_color = Graph_lib::Color::rgb(190, 155, 95);
inline const Graph_lib::Color text_color = Graph_lib::Color::rgb(235, 235, 235);
inline const Graph_lib::Color subtitle_color = Graph_lib::Color::rgb(165, 175, 190);
}


namespace history
{
inline const Graph_lib::Color header_color = Graph_lib::Color::rgb(45, 48, 52);
inline const Graph_lib::Color number_color = Graph_lib::Color::rgb(125, 125, 120);
inline const Graph_lib::Color move_color = Graph_lib::Color::rgb(45, 48, 52);
inline const Graph_lib::Color last_move_color = Graph_lib::Color::rgb(160, 115, 45);
inline const Graph_lib::Color time_color = Graph_lib::Color::rgb(190, 65, 55);
inline const Graph_lib::Color separator_color = Graph_lib::Color::rgb(190, 190, 182);
inline const Graph_lib::Color scrollbar_color = Graph_lib::Color::rgb(160, 160, 150);
}

}




