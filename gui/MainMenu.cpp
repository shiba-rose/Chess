
#include "MainMenu.h"

#include <cstdlib>
#include <iostream>

MainMenu::MainMenu(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::Window{xy, w, h, title},
      play_button_{
          Graph_lib::Point{w / 2 - 100, h / 2 - 40},
          200,
          50,
          "Play",
          play_callback
      },
      exit_button_{
          Graph_lib::Point{w / 2 - 100, h / 2 + 30},
          200,
          50,
          "Exit",
          exit_callback
      }
{
    attach(play_button_);
    attach(exit_button_);
}

void MainMenu::play_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Button>(pw);

    auto& menu = dynamic_cast<MainMenu&>(button.window());

    menu.play_requested_ = true;
}

void MainMenu::exit_callback(
    Graph_lib::Address,
    Graph_lib::Address
)
{
    std::exit(0);
}

bool MainMenu::play_requested() const
{
    return play_requested_;
}

void MainMenu::clear_play_request()
{
    play_requested_ = false;
}