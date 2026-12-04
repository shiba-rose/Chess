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

    void set_cell_size (int cell_size);

    Graph_lib::Image* image_for (Figure f);



private:
    std::vector<std::string> pieces_vec = {
        "Pawn", "Knight", "Bishop", "Rook", "Queen", "King"};
    std::vector<std::string> color_vec = {"White", "Black"};
    
    Graph_lib::Vector_ref<Graph_lib::Image> images_;

    static int index_of (Figure f);
};