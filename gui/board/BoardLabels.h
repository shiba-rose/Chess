#pragma once

#include <string>

#include "Graph.h"
#include "Point.h"


class Board_labels : public Graph_lib::Shape
{
public:
    void set_layout(Graph_lib::Point origin, int cell_size)
    {
        origin_ = origin;
        cell_size_ = cell_size;
    }

protected:
    void draw_lines() const override;

private:
    enum class Corner { top_left, bottom_right };

    void draw_label(const std::string& text, Graph_lib::Point cell_origin,
        Corner corner, Graph_lib::Color color) const;

    Graph_lib::Point origin_{0, 0};
    int cell_size_{40};
};
