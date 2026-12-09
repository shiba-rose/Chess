#include "GUI.h"

namespace Graph_lib {

Window::Window(int ww, int hh, const std::string& title) : Fl_Double_Window{ww, hh, title.c_str()}, w{ww}, h{hh} { init(); }

Window::Window(Point xy, int ww, int hh, const std::string& title)
    : Fl_Double_Window{xy.x, xy.y, ww, hh, title.c_str()}, w{ww}, h{hh}
{
  init();
}

void Window::init()
{
  resizable(this);
  show();
}

//----------------------------------------------------

void Window::draw()
{
  Fl_Double_Window::draw();
  for (unsigned int i = 0; i < shapes.size(); ++i)
    shapes[i]->draw();
}

void Window::attach(Widget& w)
{
  begin();          // FTLK: begin attaching new Fl_Widgets to this window
  w.attach(*this);  // let the Widget create its Fl_Widgets
  end();            // FTLK: stop attaching new Fl_Widgets to this window
}

void Window::detach(Widget& w) { w.hide(); }

void Window::attach(Shape& s) { shapes.push_back(&s); }

void Window::detach(Shape& s)
{
  for (unsigned int i = shapes.size(); 0 < i; --i)  // guess last attached will be first released
    if (shapes[i - 1] == &s)
      shapes.erase(shapes.begin() + (i - 1));  // &shapes[i-1]);
}

void Window::put_on_top(Shape& s)
{
  detach(s);
  attach(s);
}

int gui_main () { return Fl::run(); }

void Window::show_window()
{
    Fl_Double_Window::show();
}

void Window::hide_window()
{
    Fl_Double_Window::hide();
}

bool Window::is_shown() 
{
    return shown();
}

void wait_for_event()
{
    Fl::wait();
}

void Window::set_resizable(bool enabled)
{
    if (enabled)
    {
        resizable(this);
        size_range(0, 0, 0, 0);
    }
    else
    {
        resizable(nullptr);
        size_range(w, h, w, h);
    }
}

void Window::set_background_color(int color)
{
    Fl_Double_Window::color(static_cast<Fl_Color>(color));
    redraw();
}

int Window::centered_text_x(int window_width, const std::string& text, Font font, int font_size)
{
    const Text_metrics metrics = measure_text(text, font, font_size);

    return (window_width - metrics.width) / 2;
}


Timer::Timer(double interval, Timer_callback callback, void* data)
    : interval_{interval},
      callback_{callback},
      data_{data}
{
}

Timer::~Timer()
{
    stop();
}

void Timer::start()
{
    stop();

    Fl::add_timeout(interval_, tick, this);
}

void Timer::stop()
{
    Fl::remove_timeout(tick, this);
}

void Timer::tick(void* data)
{
    Timer* timer = static_cast<Timer*>(data);

    Fl::repeat_timeout(timer->interval_, tick, timer);

    timer->callback_(timer->data_);
}
}  // namespace Graph_lib
