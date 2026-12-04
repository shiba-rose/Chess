#pragma once

#include <string>

#include "Window.h"

namespace Graph_lib {


enum class Mouse_button
{
    Left,
    Middle,
    Right,
    Other
};
class ResizableWindow : public Window
{
public:
  ResizableWindow(Point xy, int w, int h, const std::string& title, int min_w = 100, int min_h = 100);

  int x_max () const { return Fl_Double_Window::w(); }
  int y_max () const { return Fl_Double_Window::h(); }

  void set_label (const std::string& s) { copy_label(s.c_str()); }

  using Window::resize;  

  void resize (int x, int y, int w, int h) override;
  int handle (int event) override;

  Graph_lib::Point screen_position() const;
protected:
  virtual void on_resize (int w, int h) {}

  virtual void on_click (Point p, Mouse_button button) {}
  virtual void on_scroll (Point p, int dy) {}
};

}  

