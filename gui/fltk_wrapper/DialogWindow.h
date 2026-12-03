#pragma once

#include "ResizableWindow.h"
namespace Graph_lib
{

class DialogWindow : public ResizableWindow
{
public:
    DialogWindow(Point xy, int w, int h, const std::string& title); 

    void run_modal();
    void close();

    int handle(int event) override;     
};

}