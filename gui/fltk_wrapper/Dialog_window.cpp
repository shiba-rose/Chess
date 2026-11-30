#include "Dialog_window.h"

#include <FL/Fl.H>
#include <FL/Enumerations.H>
#include "Graph.h"
#include <FL/fl_draw.H>
namespace Graph_lib
{

Dialog_window::Dialog_window( Point xy, int w, int h, const std::string& title)
    : Resizable_window{xy, w, h, title, w, h}
{
    hide();

    border(false);
    color(fl_rgb_color(255, 255, 255));

    set_modal();

    size_range(w, h, w, h);

    show();
}

void Dialog_window::run_modal()
{
    while (shown() && Fl::wait())
    {
    }
}

void Dialog_window::close()
{
    hide();
}

int Dialog_window::handle(int event)
{
    if (event == FL_KEYDOWN && Fl::event_key() == FL_Escape)
    {
        close();
        return 1;
    }

    return Resizable_window::handle(event);
}

}