
#include "screens/MainMenu.h"

#include "theme/Colors.h"
#include "theme/Font.h"
#include "theme/SizeConstans.h"

using namespace theme::main_menu;

MainMenu::MainMenu(Graph_lib::Point xy, int w, int h,
    const std::string& title)
    : Graph_lib::Window{xy, w, h, title},

    line_{
        Graph_lib::Point{(w - line_width) / 2, h / 2 - 145},
        line_width,
        line_height
    },

    title_{
        Graph_lib::Point{
            centered_text_x(w, "CHESS", title_font, title_font_size),
            h / 2 + title_y_offset
        },
        "CHESS"
    },

    subtitle_{
        Graph_lib::Point{
            centered_text_x(w, "CLASSIC CHESS GAME",
                subtitle_font, subtitle_font_size),
            h / 2 + subtitle_y_offset
        },
        "CLASSIC CHESS GAME"
    },

    play_button_{
        Graph_lib::Point{
            (w - button_width) / 2,
            h / 2 + first_button_y_offset
        },
        button_width,
        button_height,
        "Play",
        play_callback,
        button_primary_color,
        button_primary_text,
        button_primary_pressed,
        button_font,
        button_font_size
    },

    load_button_{
        Graph_lib::Point{
            (w - button_width) / 2,
            h / 2 + first_button_y_offset
                + button_height + button_gap
        },
        button_width,
        button_height,
        "Load game",
        load_callback,
        button_primary_color,
        button_primary_text,
        button_primary_pressed,
        button_font,
        button_font_size
    },

    exit_button_{
        Graph_lib::Point{
            (w - button_width) / 2,
            h / 2 + first_button_y_offset
                + 2 * (button_height + button_gap)
        },
        button_width,
        button_height,
        "Exit",
        exit_callback,
        button_secondary_color,
        button_secondary_text,
        button_secondary_pressed,
        button_font,
        button_font_size
    }
{
    set_resizable(false);
    set_background_color(background_color.as_int());

    setup_style();

    attach(line_);
    attach(title_);
    attach(subtitle_);

    attach(play_button_);
    attach(load_button_);
    attach(exit_button_);
}

void MainMenu::setup_style()
{
    line_.set_fill_color(line_color);
    line_.set_color(line_color);

    title_.set_color(text_color);
    title_.set_font(title_font);
    title_.set_font_size(title_font_size);

    subtitle_.set_color(subtitle_color);
    subtitle_.set_font(subtitle_font);
    subtitle_.set_font_size(subtitle_font_size);
}

void MainMenu::play_callback(
    Graph_lib::Address,
    Graph_lib::Address pw)
{
    auto& button =
        Graph_lib::reference_to<Graph_lib::Styled_button>(pw);

    auto& menu = dynamic_cast<MainMenu&>(button.window());

    menu.play_requested_ = true;
}

void MainMenu::load_callback(
    Graph_lib::Address,
    Graph_lib::Address pw)
{
    auto& button =
        Graph_lib::reference_to<Graph_lib::Styled_button>(pw);

    auto& menu = dynamic_cast<MainMenu&>(button.window());

    menu.load_requested_ = true;
}

void MainMenu::exit_callback(
    Graph_lib::Address,
    Graph_lib::Address pw)
{
    auto& button =
        Graph_lib::reference_to<Graph_lib::Styled_button>(pw);

    auto& menu = dynamic_cast<MainMenu&>(button.window());

    menu.hide_window();
}

bool MainMenu::play_requested() const
{
    return play_requested_;
}

void MainMenu::clear_play_request()
{
    play_requested_ = false;
}

bool MainMenu::load_requested() const
{
    return load_requested_;
}

void MainMenu::clear_load_request()
{
    load_requested_ = false;
}
