
#include "MainMenu.h"
#include "Colors.h"
#include <cstdlib>

MainMenu::MainMenu(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::Window{xy, w, h, title},

    background_{Graph_lib::Point{0, 0}, w, h},
    panel_{ Graph_lib::Point{w / 2 - 260, h / 2 - 210}, 520, 420},
    accent_{ Graph_lib::Point{w / 2 - 100, h / 2 - 125}, 200, 4 },
    title_{Graph_lib::Point{w / 2 - 85, h / 2 - 75},"CHESS"},
    subtitle_{Graph_lib::Point{w / 2 - 100, h / 2 - 40},"CLASSIC CHESS GAME"},

    play_button_{Graph_lib::Point{w / 2 - 100, h / 2 + 25}, 200, 55, "Play", play_callback},
    exit_button_{Graph_lib::Point{w / 2 - 100, h / 2 + 100}, 200 ,55, "Exit",exit_callback}
{
    set_resizable(false);


    // Основной фон.
    background_.set_fill_color(background_color);
    background_.set_color(background_color);

    // Центральная панель.
    panel_.set_fill_color(panel_color);
    panel_.set_color(panel_color);

    // Декоративная линия.
    accent_.set_fill_color(accent_color);
    accent_.set_color(accent_color);

    // Заголовок.
    title_.set_color(text_color);
    title_.set_font(Graph_lib::Font::helvetica_bold);
    title_.set_font_size(48);

    // Подзаголовок.
    subtitle_.set_color(subtitle_color);
    subtitle_.set_font(Graph_lib::Font::helvetica);
    subtitle_.set_font_size(16);

    // Добавляем элементы в окно.
    attach(background_);
    attach(panel_);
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
