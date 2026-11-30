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