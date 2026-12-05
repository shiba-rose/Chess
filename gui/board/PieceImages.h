#pragma once

#include <string>
#include <vector>

#include "Graph.h"
#include "types.h"

class PieceImages
{
public:
    explicit PieceImages(const std::string& assets_dir);

    PieceImages(const PieceImages&) = delete;
    PieceImages& operator= (const PieceImages&) = delete;

    void set_piece_size (int cell_size);

    Graph_lib::Image* image_for (Figure f);



private:
    static const std::vector<FigureType> piece_types_;
    static const std::vector<Color> colors_;

    static char color_letter(Color color);
    static char piece_letter(FigureType type);
    
    Graph_lib::Vector_ref<Graph_lib::Image> images_;

    static int index_of (Figure f);
};