#include "board/PieceImages.h"

Piece_images::Piece_images(const std::string& assets_dir)
{
  const std::string colors = "wb";
  const std::string pieces = "PNBRQK";

  for (char color : colors)
  {
    for (char piece : pieces)
    {
      const std::string path = assets_dir + "/" + color + piece + ".svg";
      images_.push_back(new Graph_lib::Image{Graph_lib::Point{0, 0}, path});
    }
  }
}

void Piece_images::set_cell_size(int cell_size)
{
  for (int i = 0; i < images_.size(); ++i)
    images_[i].set_size(cell_size, cell_size);
}

Graph_lib::Image* Piece_images::image_for(Figure f)
{
  if (f.type == FigureType::None)
    return nullptr;
  return &images_[index_of(f)];
}

int Piece_images::index_of(Figure f)
{
  return static_cast<int>(f.color) * 6 + static_cast<int>(f.type) - 1;
}