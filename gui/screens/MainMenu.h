
#pragma once

#include <string>

#include "GUI.h"

class MainMenu : public Graph_lib::Window
{
public:
    MainMenu(Graph_lib::Point xy, int w, int h, const std::string& title);

    bool play_requested() const;
    void clear_play_request();

private:
    Graph_lib::Rectangle line_;

    Graph_lib::Text title_;
    Graph_lib::Text subtitle_;

    Graph_lib::Styled_button play_button_;
    Graph_lib::Styled_button exit_button_;

    bool play_requested_ = false;

    void setup_style();

    static void play_callback(Graph_lib::Address, Graph_lib::Address);
    static void exit_callback(Graph_lib::Address, Graph_lib::Address);
};
