#pragma once

#include <string>
#include <vector>

#include "Graph.h"
#include "Point.h"

#include "types.h"


class HistoryView : public Graph_lib::Shape
{
public:
  explicit HistoryView(const std::vector<MoveRec>& moves) : moves_{moves} {}

  void set_cell (Graph_lib::Point origin, int w, int h)
  {
    origin_ = origin;
    width_ = w;
    height_ = h;
  }

  bool contains (Graph_lib::Point p) const;

  // rows > 0 — к новым ходам (вниз), rows < 0 — к старым (вверх)
  void scroll (int rows);

  // вернуться к последнему ходу
  void scroll_to_end () { offset_ = 0; }

protected:
  void draw_lines () const override;

private:
  struct Layout
  {
    int font_size;
    int padding;
    int row_height;
    int header_height;
  };

  Layout layout () const;
  int total_rows () const;
  int visible_rows () const;
  int max_offset () const;

  static std::string square_name (Coord c);
  static std::string status_text (MoveStatus s);
  static std::string move_text (const MoveRec& rec);

  const std::vector<MoveRec>& moves_;
  Graph_lib::Point origin_{0, 0};
  int width_{200};
  int height_{400};
  int offset_{0};   // на сколько строк прокручено вверх от конца списка
};