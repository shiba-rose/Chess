
namespace theme
{
namespace cell{
// Возможные ходы (клетки, на которые можно походить) отображаются кружками. 
// Размер кружка задаётся как доля размера клетки.
inline const int capture_marker_radius_percent = 45;
inline const int move_marker_radius_divisor = 6;

// Размер шрифта и отступов для подписей букв и цифр на доске задаются как доля размера клетки.
inline const int font_divisor = 5;     
inline const int margin_divisor = 25;  
inline const int margin_shift = 2;
inline const int min_margin = 2;   

// Коэффициенты смешивания цветов для выделения клеток
inline const double last_move_mix = 0.5;
inline const double selected_mix = 0.5;
inline const double check_mix = 0.8;
inline const double target_mix = 0.2;
}

namespace captured
{
inline double piece_size_percent = 0.45;    
}

}