#include <cstdlib>

#include "screens/MainMenu.h"

#include "theme/Colors.h"



MainMenu::MainMenu(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::Window{xy, w, h, title},

    accent_{Graph_lib::Point{w / 2 - 140, h / 2 - 145}, 280, 4},
    title_{Graph_lib::Point{w / 2 - 90, h / 2 - 180}, "CHESS"},
    subtitle_{Graph_lib::Point{w / 2 - 95, h / 2 - 100}, "CLASSIC CHESS GAME"},

    play_button_{
        Graph_lib::Point{w / 2 - 110, h / 2 + 25},
        220,
        55,
        "Play",
        play_callback,
        theme::button_primary_color,
        theme::button_primary_text,
        theme::button_primary_pressed,
        Graph_lib::Font::helvetica_bold,
        18
    },

    exit_button_{
        Graph_lib::Point{w / 2 - 110, h / 2 + 100},
        220,
        55,
        "Exit",
        exit_callback,
        theme::button_secondary_color,
        theme::button_secondary_text,
        theme::button_secondary_pressed,
        Graph_lib::Font::helvetica_bold,
        18
    }
{
    set_resizable(false);

    set_background_color(theme::background_color.as_int());

    // Декоративная линия.
    accent_.set_fill_color(theme::accent_color);
    accent_.set_color(theme::accent_color);

    // Заголовок.
    title_.set_color(theme::text_color);
    title_.set_font(Graph_lib::Font::helvetica_bold);
    title_.set_font_size(48);

    // Подзаголовок.
    subtitle_.set_color(theme::subtitle_color);
    subtitle_.set_font(Graph_lib::Font::helvetica);
    subtitle_.set_font_size(16);

    attach(accent_);
    attach(title_);
    attach(subtitle_);

    attach(play_button_);
    attach(exit_button_);
}

void MainMenu::play_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button =Graph_lib::reference_to<Graph_lib::Styled_button>(pw);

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