
#pragma once

#include "GUI.h"

class MainMenu : public Graph_lib::Window
{
public:
    MainMenu(Graph_lib::Point xy, int w, int h, const std::string& title);

    bool play_requested() const;
    void clear_play_request();

private:
    // Фон и оформление
    Graph_lib::Rectangle background_;
    Graph_lib::Rectangle panel_;
    Graph_lib::Rectangle accent_;

    Graph_lib::Text title_;
    Graph_lib::Text subtitle_;

    // Кнопки
    Graph_lib::Button play_button_;
    Graph_lib::Button exit_button_;

    static void play_callback(Graph_lib::Address, Graph_lib::Address);
    static void exit_callback(Graph_lib::Address, Graph_lib::Address);

    bool play_requested_ = false;
};
