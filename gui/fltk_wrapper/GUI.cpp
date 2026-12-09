#include <sstream>
#include <string>

#include "GUI.h"

using namespace Graph_lib;

void Button::attach(Window& win)
{
  pw = new Fl_Button{loc.x, loc.y, width, height, label.c_str()};
  pw->callback(reinterpret_cast<Fl_Callback*>(do_it), this);  // pass this widget
  own = &win;
}

void Styled_button::attach(Window& win)
{
    auto* button = new Fl_Button{loc.x, loc.y, width, height, label.c_str()};

    button->box(FL_ROUND_UP_BOX);

    button->color(background_color_.as_int());
    button->selection_color(pressed_color_.as_int());
    button->labelcolor(foreground_color_.as_int());


    button->labelfont(font_.as_int());
    button->labelsize(font_size_);

    button->callback(reinterpret_cast<Fl_Callback*>(do_it), this);

    pw = button;
    own = &win;
}


void Arrow_button::attach(Window& win)
{
    auto* button = new Fl_Button{
        loc.x,
        loc.y,
        width,
        height,
        "\xe2\x80\xb9"
    };

    button->box(FL_NO_BOX);
    button->color(background_color_.as_int());
    button->selection_color(background_color_.as_int());
    button->labelcolor(FL_DARK3);
    button->labelfont(FL_HELVETICA);
    button->labelsize(64);
    button->clear_visible_focus();

    button->callback(
        reinterpret_cast<Fl_Callback*>(do_it),
        this
    );

    pw = button;
    own = &win;
}

int In_box::get_int()
{
  Fl_Input& pi = reference_to<Fl_Input>(pw);
  const char* p = pi.value();
  if (!isdigit(p[0]))
    return -999999;
  return atoi(p);
}

std::string In_box::get_string()
{
  Fl_Input& pi = reference_to<Fl_Input>(pw);
  return std::string(pi.value());
}

void In_box::attach(Window& win)
{
  pw = new Fl_Input{loc.x, loc.y, width, height, label.c_str()};
  own = &win;
}

void Out_box::put(int i)
{
  Fl_Output& po = reference_to<Fl_Output>(pw);
  std::stringstream ss;
  ss << i;
  po.value(ss.str().c_str());
}

void Out_box::put(const std::string& s) { reference_to<Fl_Output>(pw).value(s.c_str()); }

void Out_box::attach(Window& win)
{
  pw = new Fl_Output{loc.x, loc.y, width, height, label.c_str()};
  own = &win;
}

int Menu::attach(Button& b)
{
  b.width = width;
  b.height = height;

  switch (k)
  {
  case horizontal:
    b.loc = Point{loc.x + offset, loc.y};
    offset += b.width;
    break;
  case vertical:
    b.loc = Point{loc.x, loc.y + offset};
    offset += b.height;
    break;
  }
  selection.push_back(&b);
  return int(selection.size() - 1);
}

int Menu::attach(Button* p)
{
  //  owned.push_back(p);
  return attach(*p);
}

void List_box::attach(Window& win)
{
    auto* browser = new Fl_Hold_Browser{
        loc.x,
        loc.y,
        width,
        height,
        label.c_str()
    };

    browser->format_char(0);

    pw = browser;
    own = &win;
}

void List_box::set_items(const std::vector<std::string>& items)
{
    auto& browser = reference_to<Fl_Hold_Browser>(pw);

    browser.clear();

    for (const std::string& item : items)
    {
        browser.add(item.c_str());
    }

    browser.label(items.empty() ? "Нет сохранений" : "");
    browser.redraw();
}

void List_box::set_style(
    Color background,
    Color foreground,
    Color selection,
    Font font,
    int font_size
)
{
    auto& browser = reference_to<Fl_Hold_Browser>(pw);

    browser.box(FL_BORDER_BOX);
    browser.color(background.as_int());
    browser.selection_color(selection.as_int());
    browser.textcolor(foreground.as_int());
    browser.textfont(font.as_int());
    browser.textsize(font_size);
    browser.labelcolor(foreground.as_int());
    browser.labelfont(font.as_int());
    browser.labelsize(font_size);
    browser.redraw();
}

int List_box::selected_index() const
{
    const auto& browser = reference_to<Fl_Hold_Browser>(pw);

    return browser.value() - 1;
}
