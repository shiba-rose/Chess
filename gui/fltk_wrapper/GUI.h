//
// This is a GUI support code to the chapters 12-16 of the book
// "Programming -- Principles and Practice Using C++" by Bjarne Stroustrup
//
#ifndef GUI_GUARD
#define GUI_GUARD

#include "Graph.h"
#include "Window.h"
#include "ResizableWindow.h"

namespace Graph_lib {

using Address = void*;
using Callback = void (*)(Address, Address);

template <class W> W& reference_to (Address pw)
{
  return *static_cast<W*>(pw);
}

class Widget
{
public:
  Widget(Point xy, int w, int h, const std::string& s, Callback cb)
      : loc{xy}, width{w}, height{h}, label{s}, do_it{cb}
  {
  }

  virtual void move (int dx, int dy)
  {
    hide();
    pw->position(loc.x += dx, loc.y += dy);
    show();
  }

  virtual void hide () { pw->hide(); }
  virtual void show () { pw->show(); }
  virtual void attach (Window&) = 0;

  Window& window () { return *own; }

  Point loc;
  int width;
  int height;
  std::string label;
  Callback do_it;

  virtual ~Widget() {}

  Widget& operator= (const Widget&) = delete;
  Widget(const Widget&) = delete;

  void set_rect(int x, int y, int w, int h)
  {
      loc = Point{x, y};
      width = w;
      height = h;

      if (pw)
      {
          pw->resize(x, y, w, h);
          pw->redraw();
      }
  }

protected:
  Window* own;
  Fl_Widget* pw;
};

struct Button : Widget
{
  Button(Point xy, int w, int h, const std::string& label, Callback cb)
      : Widget{xy, w, h, label, cb} {}

  void attach (Window&);
};

struct Styled_button : Button
{
    Styled_button(
        Point xy, int w, int h, const std::string& label, Callback cb,
        Color background, Color foreground, Color pressed,
        Font font, int font_size
    )
        : Button{xy, w, h, label, cb},
          background_color_{background},
          foreground_color_{foreground},
          pressed_color_{pressed},
          font_{font},
          font_size_{font_size}
    {}

    void attach(Window& win) override;

private:
    Color background_color_;
    Color foreground_color_;
    Color pressed_color_;
    Font font_;
    int font_size_;
};

struct Arrow_button : Button
{
    Arrow_button(Point xy, int w, int h, Callback cb, Color background)
        : Button{xy, w, h, "", cb}, background_color_{background}
    {
    }

    void attach(Window& win) override;

private:
    Color background_color_;
};

struct In_box : Widget
{
  In_box(Point xy, int w, int h, const std::string& s)
      : Widget{xy, w, h, s, nullptr} {}

  int get_int ();
  std::string get_string ();
  void attach (Window& win);
};

struct Out_box : Widget
{
  Out_box(Point xy, int w, int h, const std::string& s)
      : Widget{xy, w, h, s, nullptr} {}

  void put (int);
  void put (const std::string&);
  void attach (Window& win);
};

struct List_box : Widget
{
    List_box(Point xy, int w, int h, const std::string& label = "")
        : Widget{xy, w, h, label, nullptr}
    {
    }

    void attach(Window& win) override;
    void set_items(const std::vector<std::string>& items);
    void set_style(Color background, Color foreground, Color selection,
                   Font font, int font_size);
    int selected_index() const;
};

struct Menu : Widget
{
  enum Kind { horizontal, vertical };

  Menu(Point xy, int w, int h, Kind kk, const std::string& label)
      : Widget{xy, w, h, label, nullptr}, k{kk}, offset{0}
  {
  }

  Vector_ref<Button> selection;
  Kind k;
  int offset;

  int attach (Button& b);
  int attach (Button* p);

  void show ()
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].show();
  }

  void hide ()
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].hide();
  }

  void move (int dx, int dy)
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].move(dx, dy);
  }

  void attach (Window& win)
  {
    for (int i = 0; i < selection.size(); ++i)
      win.attach(selection[i]);
    own = &win;
  }
};

}  // namespace Graph_lib

#endif  // GUI_GUARD
