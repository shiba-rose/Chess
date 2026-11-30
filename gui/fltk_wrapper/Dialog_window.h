#pragma once

#include "Resizable_window.h"
namespace Graph_lib
{

class Dialog_window : public Resizable_window
{
public:
    Dialog_window(Point xy, int w, int h, const std::string& title); 

    void run_modal();
    void close();

    int handle(int event) override;     
};

}