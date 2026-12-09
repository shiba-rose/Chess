#pragma once

#include <string>

#include "DialogWindow.h"

class MessageDialog : public Graph_lib::DialogWindow
{
public:
    MessageDialog(Graph_lib::Point position, const std::string& message);

    void run();

protected:
    void on_click(Graph_lib::Point p, Graph_lib::Mouse_button button) override;

private:
    static constexpr int dialog_width = 460;
    static constexpr int dialog_height = 170;

    static constexpr int button_x = 160;
    static constexpr int button_y = 110;
    static constexpr int button_width = 140;
    static constexpr int button_height = 40;

    Graph_lib::Text title_;
    Graph_lib::Text message_;
    Graph_lib::Rectangle ok_button_;
    Graph_lib::Text ok_text_;
};

void show_message(Graph_lib::ResizableWindow& parent, const std::string& message);