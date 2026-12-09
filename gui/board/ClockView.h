#pragma once

#include "Graph.h"
#include "Point.h"

#include <string>


#pragma once

#include "Graph.h"
#include "Point.h"

#include <string>

class ClockView : public Graph_lib::Shape
{
public:
    ClockView() = default;

    void set_rect(Graph_lib::Point origin, int width, int height);
    void set_seconds(int seconds);
    void set_active(bool active);

protected:
    void draw_lines() const override;

private:
    Graph_lib::Point origin_{};
    int width_{};
    int height_{};
    int seconds_{};
    bool active_{};
};
