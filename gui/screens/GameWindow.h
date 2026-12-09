#pragma once

#include <string>
#include <optional>
#include <chrono>

#include "Game.h"
#include "GUI.h"
#include "ResizableWindow.h"

#include "board/BoardView.h"
#include "board/ClockView.h"
#include "board/CapturedPiecesView.h"
#include "screens/HistoryView.h"
#include "theme/SizeConstans.h"

class DocumentDriver;

class GameWindow : public Graph_lib::ResizableWindow
{
public:
    GameWindow(Graph_lib::Point xy, int w, int h,
        const std::string& title, DocumentDriver* document_driver);

    bool return_requested() const;

    void load_game(Game game, double white_seconds, double black_seconds, std::size_t slot_index);

protected:
    void on_resize (int w, int h) override;
    void on_click (Graph_lib::Point p, Graph_lib::Mouse_button button) override;
    void on_scroll (Graph_lib::Point p, int dy) override;

private:
    void update_layout (int w, int h);

    void handle_cell_click(Coord c);
    void handle_move_result(Coord from, Coord to, const MoveResult& result);

    void select_cell(Coord c);
    void clear_selection();

    bool is_own_figure(Coord c) const;

    std::optional<FigureType> ask_promotion_figure(Coord c);

    void handle_applied_move(Coord from,Coord to,const MoveResult& result);
    void handle_rejected_move(Coord c);

    static bool is_applied_outcome(Outcome outcome);
    
    static void back_callback( Graph_lib::Address, Graph_lib::Address);

    Game game_;
    std::optional<Coord> selected_cell_;
    BoardView board_view_{*this, game_.board(), CHESS_ASSETS_DIR};
    std::vector<HistoryEntry> history_entries_;
    HistoryView history_view_{history_entries_, CHESS_ASSETS_DIR};

    CapturedPiecesView white_captured_view_
        {game_.state().captured_figures, Color::White, CHESS_ASSETS_DIR};

    CapturedPiecesView black_captured_view_
        {game_.state().captured_figures, Color::Black, CHESS_ASSETS_DIR};

    Graph_lib::Arrow_button back_button_; 
  
    bool return_requested_ = false;

    // Таймер
    using Clock = std::chrono::steady_clock;

    Clock::duration white_time_{theme::timer::initial_time};
    Clock::duration black_time_{theme::timer::initial_time};

    Clock::time_point last_tick_{Clock::now()};

    Clock::duration& time_of(Color color);
    void update_clock();
    static void clock_callback(void* data);
    
    Graph_lib::Timer clock_timer_;

    ClockView white_clock_view_;
    ClockView black_clock_view_;
    void update_clock_views();

    std::optional<Color> time_loser_{};
    bool is_game_over() const;

    Graph_lib::Styled_button new_game_button_;

    DocumentDriver* document_driver_ = nullptr;
    std::optional<std::size_t> current_slot_;

    Graph_lib::Styled_button save_button_;

    void start_new_game();
    static void new_game_callback(Graph_lib::Address, Graph_lib::Address);

    static void save_callback(Graph_lib::Address, Graph_lib::Address);
    void show_message(const std::string& message);
    void save_game();

    
};