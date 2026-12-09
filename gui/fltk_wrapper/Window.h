#ifndef WINDOW_GUARD
#define WINDOW_GUARD 1

#include <string>
#include <vector>

#include "Point.h"
#include "fltk.h"
#include "Graph.h"

namespace Graph_lib {

class Shape;  // "forward declare" Shape
class Widget;

class Window : public Fl_Double_Window
{
public:
  using Fl_Double_Window::resize;

  Window(int w, int h, const std::string& title);            // let the system pick the location
  Window(Point xy, int w, int h, const std::string& title);  // top left corner in xy

  virtual ~Window() {}

  int x_max () const { return w; }

  int y_max () const { return h; }

  void resize (int ww, int hh)
  {
    w = ww, h = hh;
    size(ww, hh);
  }

  void set_label (const std::string& s) { label(s.c_str()); }

  void attach (Shape& s);
  void attach (Widget& w);

  void detach (Shape& s);   // remove s from shapes
  void detach (Widget& w);  // remove w from window (deactivate callbacks)

  void put_on_top (Shape& s);  // put p on top of other shapes

  void show_window();
  void hide_window();
  bool is_shown();

  void set_resizable(bool enabled);

  void set_background_color(int color);

  static int centered_text_x(int window_width, const std::string& text, Font font, int font_size);
protected:
  void draw ();

private:
  std::vector<Shape*> shapes;  // shapes attached to window
  int w, h;                    // window size

  void init ();
};

int gui_main ();  // invoke GUI library's main event loop

void wait_for_event();

inline int x_max () { return Fl::w(); }  // width of screen in pixels

inline int y_max () { return Fl::h(); }  // height of screen in pixels


using Timer_callback = void (*)(void*);

class Timer
{
public:
    Timer(double interval, Timer_callback callback, void* data);

    ~Timer();

    Timer(const Timer&) = delete;
    Timer& operator=(const Timer&) = delete;
  
    void start();
    void stop();

private:
    static void tick(void* data);

    double interval_;
    Timer_callback callback_;
    void* data_;
};

}  // namespace Graph_lib

#endif  // WINDOW_GUARD
