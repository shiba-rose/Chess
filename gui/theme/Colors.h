#pragma once

#include "Graph.h"

inline const Graph_lib::Color light_color = Graph_lib::Color::rgb(240, 217, 181);
inline const Graph_lib::Color dark_color = Graph_lib::Color::rgb(181, 136, 99);


inline const Graph_lib::Color selected_color = Graph_lib::Color::rgb(246, 246, 105);
inline const Graph_lib::Color last_move_color = Graph_lib::Color::rgb(246, 246, 105);
inline const Graph_lib::Color target_color   = Graph_lib::Color::rgb(0, 0, 0);    
inline const Graph_lib::Color check_color    = Graph_lib::Color::rgb(255, 0, 0);

inline const double last_move_mix = 0.5;
inline const double selected_mix = 0.5;
inline const double check_mix = 0.8;
inline const double target_mix = 0.2;

inline const Graph_lib::Color background_color = Graph_lib::Color::rgb(24, 30, 42);
inline const Graph_lib::Color panel_color = Graph_lib::Color::rgb(35, 44, 60);
inline const Graph_lib::Color accent_color =Graph_lib::Color::rgb(190, 155, 95);
inline const Graph_lib::Color text_color = Graph_lib::Color::rgb(235, 235, 235);
inline const Graph_lib::Color subtitle_color = Graph_lib::Color::rgb(165, 175, 190);
inline const Graph_lib::Color game_background_color = Graph_lib::Color::rgb(231, 231, 226);


inline const Graph_lib::Color button_primary_color =
    Graph_lib::Color::rgb(190, 155, 95);

inline const Graph_lib::Color button_primary_pressed =
    Graph_lib::Color::rgb(155, 120, 65);

inline const Graph_lib::Color button_secondary_color =
    Graph_lib::Color::rgb(48, 59, 78);

inline const Graph_lib::Color button_secondary_pressed =
    Graph_lib::Color::rgb(65, 78, 98);

inline const Graph_lib::Color button_primary_text =
    Graph_lib::Color::rgb(24, 30, 42);
