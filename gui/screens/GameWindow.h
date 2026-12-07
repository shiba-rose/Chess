#pragma once

#include <string>
#include <optional>

#include "Game.h"
#include "GUI.h"
#include "ResizableWindow.h"

#include "board/BoardView.h"
#include "screens/HistoryView.h"



class GameWindow : public Graph_lib::ResizableWindow
{
public:
  GameWindow(Graph_lib::Point xy, int w, int h, const std::string& title);
  bool return_requested() const;

protected:
  void on_resize (int w, int h) override;
  void on_click (Graph_lib::Point p, Graph_lib::Mouse_button button) override;
  void on_scroll (Graph_lib::Point p, int dy) override;

private:
  void update_layout (int w, int h);
  void handle_cell_click(Coord c);

  void select_cell(Coord c);
  void clear_selection();

  Game game_;
  std::optional<Coord> selected_cell_;
  BoardView board_view_{*this, game_.board(), CHESS_ASSETS_DIR};
  std::vector<MoveRec> moves_;
  HistoryView history_view_{moves_};

  void handle_move_result(Coord from, Coord to, const MoveResult& result, bool promotion_retry = false);

  Graph_lib::Arrow_button back_button_; 
  
  bool return_requested_ = false;
  static void back_callback( Graph_lib::Address, Graph_lib::Address);
};