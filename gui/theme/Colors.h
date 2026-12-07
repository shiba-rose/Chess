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
inline const Graph_lib::Color background_color = Graph_lib::Color::rgb(24, 30, 42); 
inline const Graph_lib::Color game_background_color = Graph_lib::Color::rgb(231, 231, 226);   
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
}




