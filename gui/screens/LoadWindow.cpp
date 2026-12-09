#include "screens/LoadWindow.h"

#include "dialogs/MessageDialog.h"
#include "doc-drv-err.h"
#include "theme/Colors.h"
#include "theme/Font.h"
#include "theme/SizeConstans.h"

#include <algorithm>

namespace
{
    constexpr int minimum_width = 500;
    constexpr int minimum_height = 400;

    constexpr int horizontal_margin = 38;
    constexpr int title_x = 40;
    constexpr int title_y = 72;
    constexpr int accent_line_y = 91;
    constexpr int accent_line_width = 190;
    constexpr int accent_line_height = 4;
    constexpr int subtitle_y = 122;

    constexpr int list_y = 150;
    constexpr int list_bottom_gap = 22;

    constexpr int button_width = 145;
    constexpr int button_height = 48;
    constexpr int button_gap = 18;
    constexpr int button_bottom_margin = 25;
}

LoadWindow::LoadWindow(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title,
    DocumentDriver& driver
)
    : Graph_lib::ResizableWindow{
        xy,
        w,
        h,
        title,
        minimum_width,
        minimum_height
    },

    driver_{driver},

    accent_line_{
        Graph_lib::Point{title_x, accent_line_y},
        accent_line_width,
        accent_line_height
    },

    title_{
        Graph_lib::Point{title_x, title_y},
        "Сохранённые игры"
    },

    subtitle_{
        Graph_lib::Point{title_x, subtitle_y},
        "Выберите партию, чтобы продолжить игру"
    },

    list_box_{
        Graph_lib::Point{horizontal_margin, list_y},
        w - 2 * horizontal_margin,
        h - list_y - 95
    },

    load_button_{
        Graph_lib::Point{0, 0},
        button_width,
        button_height,
        "Загрузить",
        load_callback,
        theme::main_menu::button_primary_color,
        theme::main_menu::button_primary_text,
        theme::main_menu::button_primary_pressed,
        theme::main_menu::button_font,
        theme::main_menu::button_font_size
    },

    delete_button_{
        Graph_lib::Point{0, 0},
        button_width,
        button_height,
        "Удалить",
        delete_callback,
        theme::main_menu::button_secondary_color,
        theme::main_menu::button_secondary_text,
        theme::main_menu::button_secondary_pressed,
        theme::main_menu::button_font,
        theme::main_menu::button_font_size
    },

    back_button_{
        Graph_lib::Point{0, 0},
        button_width,
        button_height,
        "Назад",
        back_callback,
        theme::main_menu::button_secondary_color,
        theme::main_menu::button_secondary_text,
        theme::main_menu::button_secondary_pressed,
        theme::main_menu::button_font,
        theme::main_menu::button_font_size
    }
{
    set_background_color(theme::main_menu::background_color.as_int());

    accent_line_.set_fill_color(theme::main_menu::line_color);
    accent_line_.set_color(theme::main_menu::line_color);

    title_.set_color(theme::main_menu::text_color);
    title_.set_font(theme::main_menu::title_font);
    title_.set_font_size(30);

    subtitle_.set_color(theme::main_menu::subtitle_color);
    subtitle_.set_font(theme::main_menu::subtitle_font);
    subtitle_.set_font_size(15);

    attach(accent_line_);
    attach(title_);
    attach(subtitle_);
    attach(list_box_);

    list_box_.set_style(
        theme::main_menu::button_secondary_color,
        theme::main_menu::button_secondary_text,
        theme::main_menu::button_primary_color,
        theme::main_menu::button_font,
        17
    );

    attach(load_button_);
    attach(delete_button_);
    attach(back_button_);

    refresh_list();
    update_layout(w, h);
}

void LoadWindow::on_resize(int w, int h)
{
    update_layout(w, h);
}

void LoadWindow::update_layout(int w, int h)
{
    const int total_width = 3 * button_width + 2 * button_gap;
    const int first_button_x = (w - total_width) / 2;
    const int button_y = h - button_height - button_bottom_margin;
    const int list_height = std::max(100, button_y - list_y - list_bottom_gap);

    list_box_.set_rect(
        horizontal_margin,
        list_y,
        w - 2 * horizontal_margin,
        list_height
    );

    load_button_.set_rect(
        first_button_x,
        button_y,
        button_width,
        button_height
    );

    delete_button_.set_rect(
        first_button_x + button_width + button_gap,
        button_y,
        button_width,
        button_height
    );

    back_button_.set_rect(
        first_button_x + 2 * (button_width + button_gap),
        button_y,
        button_width,
        button_height
    );

    redraw();
}

void LoadWindow::refresh_list()
{
    std::vector<std::string> names;
    const auto& slots = driver_.slots();

    names.reserve(slots.size());

    for (const Slot& slot : slots)
        names.push_back(slot.name());

    list_box_.set_items(names);
}

void LoadWindow::load_selected()
{
    const int index = list_box_.selected_index();

    if (index < 0 ||
        static_cast<std::size_t>(index) >= driver_.count_slots())
    {
        return;
    }

    load_index_ = static_cast<std::size_t>(index);
    hide_window();
}

void LoadWindow::delete_selected()
{
    const int index = list_box_.selected_index();

    if (index < 0 ||
        static_cast<std::size_t>(index) >= driver_.count_slots())
    {
        return;
    }

    try
    {
        driver_.del_game(static_cast<std::size_t>(index));
        refresh_list();
    }
    catch (const DocError& e)
    {
        show_message(*this, e.what());
    }
}

void LoadWindow::load_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);
    auto& window = dynamic_cast<LoadWindow&>(button.window());
    window.load_selected();
}

void LoadWindow::delete_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);
    auto& window = dynamic_cast<LoadWindow&>(button.window());
    window.delete_selected();
}

void LoadWindow::back_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);
    auto& window = dynamic_cast<LoadWindow&>(button.window());

    window.back_requested_ = true;
    window.hide_window();
}

bool LoadWindow::load_requested() const
{
    return load_index_.has_value();
}

std::optional<std::size_t> LoadWindow::load_index() const
{
    return load_index_;
}

bool LoadWindow::back_requested() const
{
    return back_requested_;
}

void LoadWindow::clear_load_request()
{
    load_index_.reset();
}

void LoadWindow::clear_back_request()
{
    back_requested_ = false;
}
