#include "dialogs/MessageDialog.h"

MessageDialog::MessageDialog(Graph_lib::Point position, const std::string& message)
    : Graph_lib::DialogWindow{position, dialog_width, dialog_height, "Message"},
      message_{Graph_lib::Point{20, 65}, message},
      ok_button_{Graph_lib::Point{button_x, button_y}, button_width, button_height},
      ok_text_{Graph_lib::Point{button_x + 53, button_y + 26}, "OK"}
{
    message_.set_font_size(16);

    ok_button_.set_color(Graph_lib::Color::black);
    ok_button_.set_fill_color(Graph_lib::Color::white);

    ok_text_.set_font(Graph_lib::Font::helvetica_bold);
    ok_text_.set_font_size(16);

    attach(message_);
    attach(ok_button_);
    attach(ok_text_);
}

void MessageDialog::run()
{
    run_modal();
}

void MessageDialog::on_click(Graph_lib::Point p, Graph_lib::Mouse_button button)
{
    if (button != Graph_lib::Mouse_button::Left)
    {
        return;
    }

    if (p.x >= button_x && p.x < button_x + button_width &&
        p.y >= button_y && p.y < button_y + button_height)
    {
        close();
    }
}