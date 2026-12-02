#pragma once

#include <string>
#include <optional>

#include "BoardView.h"
#include "Resizable_window.h"
#include "Game.h"
#include "GUI.h"

class GameWindow : public Graph_lib::Resizable_window
{
public:
  GameWindow(Graph_lib::Point xy, int w, int h, const std::string& title);
  bool return_requested() const;

protected:
  void on_resize (int w, int h) override;
  void on_click (Graph_lib::Point p, Graph_lib::Mouse_button button) override;

private:
  void update_layout (int w, int h);
  void handle_cell_click(Coord c);

  void select_cell(Coord c);
  void clear_selection();

  Game game_;
  std::optional<Coord> selected_cell_;
  BoardView board_view_{*this, game_.board(), "C:/project/Chess/assets"};
  void handle_move_result(Coord from, Coord to, const MoveResult& result, bool promotion_retry = false);

  Graph_lib::Arrow_button back_button_; 
  
  bool return_requested_ = false;
  static void back_callback( Graph_lib::Address, Graph_lib::Address);
};