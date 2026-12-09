
#include "dialogs/SaveNameDialog.h"
#include "Graph.h"

SaveNameDialog::SaveNameDialog(Graph_lib::Point position)
    : Graph_lib::DialogWindow{
        position,
        dialog_width,
        dialog_height,
        "Сохранить игру"
    },
    title_{
        Graph_lib::Point{180, 35},
        "Сохранить игру"
     },
    name_box_{
        Graph_lib::Point{55, 65},
        370,
        32,
        "Имя"
    },
    save_button_{
        Graph_lib::Point{save_x, button_y},
        button_width,
        button_height
    },
    save_text_{
        Graph_lib::Point{save_x + 25, button_y + 26},
        "Сохранить"
    },
    cancel_button_{
        Graph_lib::Point{cancel_x, button_y},
        button_width,
        button_height
    },
    cancel_text_{
        Graph_lib::Point{cancel_x + 29, button_y + 26},
        "Отмена"
    }
{   
    title_.set_font(Graph_lib::Font::helvetica_bold);
    title_.set_font_size(20);
    title_.set_color(Graph_lib::Color::black);


    save_button_.set_color(Graph_lib::Color::black);
    save_button_.set_fill_color(Graph_lib::Color::white);

    cancel_button_.set_color(Graph_lib::Color::black);
    cancel_button_.set_fill_color(Graph_lib::Color::white);

    save_text_.set_font(Graph_lib::Font::helvetica_bold);
    save_text_.set_font_size(16);

    cancel_text_.set_font(Graph_lib::Font::helvetica_bold);
    cancel_text_.set_font_size(16);

    attach(title_);
    attach(name_box_);

    attach(save_button_);
    attach(save_text_);

    attach(cancel_button_);
    attach(cancel_text_);
}

std::optional<std::string> SaveNameDialog::run()
{
    run_modal();
    return name_;
}

void SaveNameDialog::on_click(
    Graph_lib::Point p,
    Graph_lib::Mouse_button button)
{
    if (button != Graph_lib::Mouse_button::Left)
        return;

    if (p.y < button_y || p.y >= button_y + button_height)
        return;

    if (p.x >= save_x && p.x < save_x + button_width)
    {
        const std::string name = name_box_.get_string();

        if (!name.empty())
        {
            name_ = name;
            close();
        }

        return;
    }

    if (p.x >= cancel_x && p.x < cancel_x + button_width)
    {
        close();
    }
}
