#include <algorithm>
#include <stdexcept>

#include "board/PieceImages.h"


const std::vector<FigureType> PieceImages::piece_types_ = {
    FigureType::Pawn,
    FigureType::Knight,
    FigureType::Bishop,
    FigureType::Rook,
    FigureType::Queen,
    FigureType::King
};


const std::vector<Color> PieceImages::colors_ = {
    Color::White,
    Color::Black
};


char PieceImages::color_letter(Color color)
{
    switch (color)
    {
        case Color::White: return 'w';
        case Color::Black: return 'b';
    }

    throw std::invalid_argument("Invalid color");
}


char PieceImages::piece_letter(FigureType type)
{
    switch (type)
    {
        case FigureType::Pawn:   return 'P';
        case FigureType::Knight: return 'N';
        case FigureType::Bishop: return 'B';
        case FigureType::Rook:   return 'R';
        case FigureType::Queen:  return 'Q';
        case FigureType::King:   return 'K';
        case FigureType::None:   return '?';
    }

    throw std::invalid_argument("Invalid piece type");
}


PieceImages::PieceImages(const std::string& assets_dir)
{
    for (Color color : colors_)
    {
        for (FigureType type : piece_types_)
        {
            const std::string path = assets_dir + "/" + color_letter(color) + piece_letter(type) + ".svg";

            images_.push_back(new Graph_lib::Image{Graph_lib::Point{0, 0}, path});
        }
    }
}


void PieceImages::set_piece_size(int cell_size)
{
  for (int i = 0; i < images_.size(); ++i)
  { 
    images_[i].set_size(cell_size, cell_size);
  }
}


Graph_lib::Image* PieceImages::image_for(Figure f)
{
    if (f.type == FigureType::None)
    {
        return nullptr;
    }

    const int index = index_of(f);

    if (index < 0)
    {
        return nullptr;
    }

    return &images_[index];
}



int PieceImages::index_of(Figure f)
{
    auto color_it = std::find(colors_.begin(), colors_.end(), f.color);
    auto piece_it = std::find(piece_types_.begin(), piece_types_.end(), f.type);

    if (color_it == colors_.end() || piece_it == piece_types_.end())
    {
        return -1;
    }

    const int color_index = static_cast<int>(color_it - colors_.begin());
    const int piece_index = static_cast<int>(piece_it - piece_types_.begin());

    return color_index * static_cast<int>(piece_types_.size()) + piece_index;
}