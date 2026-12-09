#pragma once
#include <chrono>

namespace theme
{
namespace main_menu
{
inline int line_width = 280;
inline int line_height = 4;

inline int title_font_size = 48;
inline int subtitle_font_size = 16;

inline int button_width = 220;
inline int button_height = 55;
inline int button_gap = 20;
inline int button_font_size = 18;

inline int title_y_offset = -180;
inline int subtitle_y_offset = -100;
inline int first_button_y_offset = 25;
}

namespace game_window
{
inline int minimum_window_width = 1100;
inline int minimum_window_height = 600;

inline int minimum_history_width = 200;
inline int history_width_divisor = 4;

inline int vertical_layout_reserve = 80;
inline int history_margin = 10;

inline int back_button_x = 10;
inline int back_button_y = -5;
inline int back_button_width = 40;
inline int back_button_height = 40;

inline int history_left_extension = 40;

inline int new_game_button_width = 180;
inline int new_game_button_height = 40;
inline int new_game_button_gap = 10;
}

namespace timer
{
inline int clock_width = 110;
inline int clock_height = 32;
inline int clock_gap = 4; 

using Clock = std::chrono::steady_clock;
inline Clock::duration initial_time = std::chrono::minutes{10};
inline double clock_tick_seconds = 0.01;
}

namespace captured
{
inline int column_width = 30;
inline int piece_size = 24;
inline int height = 400; 

inline int board_column_gap = 4;
inline int piece_horizontal_padding = 2;
inline int piece_column_gap = 4; 

inline int column_count = 2;

}


namespace history
{
inline int font_width_divisor = 12;
inline int font_height_divisor = 28;

inline int minimum_font_size = 10;
inline int maximum_font_size = 18;

inline int row_height_multiplier = 2;

inline int image_vertical_padding = 4;
inline int maximum_image_size = 24;
inline int image_text_gap = 5;

inline int separator_height = 1;

inline int white_column_percent = 15;
inline int black_column_percent = 58;

inline int scrollbar_offset = 6;
inline int scrollbar_width = 3;

inline int vertical_margin = 12;
}

}
