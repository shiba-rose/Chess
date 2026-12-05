#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Game.h"
#include "GUI.h"
#include "ResizableWindow.h"

#include "board/BoardView.h"
#include "screens/HistoryView.h"
#include "theme/Colors.h"

class GameWindow : public Graph_lib::ResizableWindow
{
public:
    GameWindow(Graph_lib::Point xy, int w, int h, const std::string& title);

    bool return_requested() const;

protected:
    void on_resize(int w, int h) override;
    void on_click(Graph_lib::Point p, Graph_lib::Mouse_button button) override;
    void on_scroll(Graph_lib::Point p, int dy) override;

private:
    // Обработка взаимодействия с доской и ходами.
    void update_layout(int w, int h);
    void handle_cell_click(Coord c);
    void select_cell(Coord c);
    void clear_selection();
    bool is_own_figure(Coord c) const;

    void handle_move_result(Coord from, Coord to, const MoveResult& result);
    void handle_applied_move(Coord from, Coord to, const MoveResult& result);
    void handle_rejected_move(Coord to);
    std::optional<FigureType> choose_promotion_figure(Coord promotion_cell);
    static bool is_applied_outcome(Outcome outcome);

    
    void restart_game();

    static void back_callback(Graph_lib::Address, Graph_lib::Address);
    static void restart_callback(Graph_lib::Address, Graph_lib::Address);

    // Константы раскладки окна.
    static constexpr int min_window_width = 800;
    static constexpr int min_window_height = 600;
    static constexpr int reserved_bottom_height = 80;

    static constexpr int min_history_column_width = 280;
    static constexpr int history_width_divisor = 3;
    static constexpr int history_height_numerator = 3;
    static constexpr int history_height_denominator = 4;
    static constexpr int history_margin = 12;

    static constexpr int restart_button_height = 44;
    static constexpr int restart_button_gap = 12;

    static constexpr int back_button_x = 10;
    static constexpr int back_button_y = -5;
    static constexpr int back_button_size = 40;

    
    Game game_;
    std::optional<Coord> selected_cell_;

    
    BoardView board_view_{*this, game_.board(), CHESS_ASSETS_DIR};

    std::vector<MoveRec> moves_;
    HistoryView history_view_{moves_};

    Graph_lib::Styled_button restart_button_ {
        Graph_lib::Point{0, 0},
        200,
        restart_button_height,
        "Play again",
        restart_callback,
        theme::button_primary_color,
        theme::button_primary_text,
        theme::button_primary_pressed,
        Graph_lib::Font::helvetica_bold,
        16
    };

    Graph_lib::Arrow_button back_button_ {
        Graph_lib::Point{back_button_x, back_button_y},
        back_button_size,
        back_button_size,
        back_callback,
        theme::game_background_color
    };

    bool return_requested_ = false;
};
