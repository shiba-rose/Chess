#include <FL/Fl.H>
#include <FL/Enumerations.H>
#include "Graph.h"
#include <FL/fl_draw.H>

#include "DialogWindow.h"
namespace Graph_lib
{

DialogWindow::DialogWindow( Point xy, int w, int h, const std::string& title)
    : ResizableWindow{xy, w, h, title, w, h}
{
    hide();

    border(false);
    color(fl_rgb_color(255, 255, 255));

    set_modal();

    size_range(w, h, w, h);

    show();
}

void DialogWindow::run_modal()
{
    while (shown() && Fl::wait())
    {
    }
}

void DialogWindow::close()
{
    hide();
}

int DialogWindow::handle(int event)
{
    if (event == FL_KEYDOWN && Fl::event_key() == FL_Escape)
    {
        close();
        return 1;
    }

    return ResizableWindow::handle(event);
}

}