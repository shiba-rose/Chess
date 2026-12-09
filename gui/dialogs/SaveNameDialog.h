
#pragma once

#include <optional>
#include <string>

#include "DialogWindow.h"
#include "GUI.h"

class SaveNameDialog : public Graph_lib::DialogWindow
{
public:
    explicit SaveNameDialog(Graph_lib::Point position);

    std::optional<std::string> run();

protected:
    void on_click(Graph_lib::Point p, Graph_lib::Mouse_button button) override;

private:
    static constexpr int dialog_width = 520;
    static constexpr int dialog_height = 190;

    static constexpr int save_x = 70;
    static constexpr int cancel_x = 230;
    static constexpr int button_y = 125;
    static constexpr int button_width = 120;
    static constexpr int button_height = 40;

    Graph_lib::Text title_;
    Graph_lib::In_box name_box_;

    Graph_lib::Rectangle save_button_;
    Graph_lib::Text save_text_;

    Graph_lib::Rectangle cancel_button_;
    Graph_lib::Text cancel_text_;

    std::optional<std::string> name_;
};
