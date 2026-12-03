#pragma once

#include <string>

#include "Graph.h"
#include "types.h"


class Piece_images
{
public:
  explicit Piece_images(const std::string& assets_dir);

  Piece_images(const Piece_images&) = delete;
  Piece_images& operator= (const Piece_images&) = delete;

  void set_cell_size (int cell_size);

  Graph_lib::Image* image_for (Figure f);

private:
  static int index_of (Figure f);

  Graph_lib::Vector_ref<Graph_lib::Image> images_;
};