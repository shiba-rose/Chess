#include "ResizableWindow.h"

namespace Graph_lib 
{

ResizableWindow::ResizableWindow(Point xy, int w, int h, const std::string& title, int min_w, int min_h)
    : Window{xy, w, h, title}
    
{
  size_range(min_w, min_h);
}

void ResizableWindow::resize(int x, int y, int w, int h)
{
  Fl_Double_Window::resize(x, y, w, h);
  on_resize(w, h);
}

int ResizableWindow::handle(int event)
{
    const int base_result = Fl_Double_Window::handle(event);

    if (base_result != 0)
    {
        return base_result;
    }

    if (event == FL_MOUSEWHEEL)
    {
        on_scroll(
            Point{Fl::event_x(), Fl::event_y()},
            Fl::event_dy()
        );

        return 1;
    }

    if (event == FL_PUSH)
    {
        Mouse_button button = Mouse_button::Other;

        switch (Fl::event_button())
        {
        case FL_LEFT_MOUSE:
            button = Mouse_button::Left;
            break;

        case FL_MIDDLE_MOUSE:
            button = Mouse_button::Middle;
            break;

        case FL_RIGHT_MOUSE:
            button = Mouse_button::Right;
            break;
        }

        on_click(
            Point{Fl::event_x(), Fl::event_y()},
            button
        );

        return 1;
    }

    return 0;
}

Graph_lib::Point ResizableWindow::screen_position() const
{
    return Graph_lib::Point{x_root(), y_root()};
}

}  