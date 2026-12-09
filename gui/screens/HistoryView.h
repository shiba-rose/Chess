
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "Graph.h"
#include "Point.h"
#include "types.h"
#include "board/PieceImages.h"

struct HistoryEntry
{
    Color color;
    std::optional<MoveRec> move;
    bool time_expired = false;
};

class HistoryView : public Graph_lib::Shape
{
public:
    HistoryView(const std::vector<HistoryEntry>& entries,
        const std::string& assets_dir)
        : entries_{entries}, images_{assets_dir}
    {}

    void set_cell(Graph_lib::Point origin, int w, int h)
    {
        origin_ = origin;
        width_ = w;
        height_ = h;
    }

    void set_current_move(Color color)
    {
        current_move_ = color;
    }

    bool contains(Graph_lib::Point p) const;

    // rows > 0 — к новым ходам (вниз), rows < 0 — к старым (вверх).
    void scroll(int rows);

    // Вернуться к последнему ходу.
    void scroll_to_end()
    {
        offset_ = 0;
    }

protected:
    void draw_lines() const override;

private:
    struct Layout
    {
        int font_size;
        int padding;
        int row_height;
        int header_height;
        int image_size;
    };

    Layout layout() const;

    int total_rows() const;
    int visible_rows() const;
    int max_offset() const;

    static std::string square_name(Coord c);
    static std::string promotion_text(const MoveRec& rec);
    static std::string result_text(const MoveRec& rec);
    static std::string action_text(const MoveRec& rec);
    static std::string move_text(const MoveRec& rec);

    const std::vector<HistoryEntry>& entries_;

    Graph_lib::Point origin_{0, 0};
    int width_{200};
    int height_{400};

    int offset_{0};

    Color current_move_{Color::White};

    mutable PieceImages images_;
};
