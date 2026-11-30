#include "GameWindow.h"
#include "PromotionDialog.h"

#include <iostream>
#include <algorithm>

GameWindow::GameWindow(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::Resizable_window{xy, w, h, title, 800, 600}
{
    update_layout(w, h);
}

void GameWindow::on_resize(int w, int h)
{
    update_layout(w, h);
}


void GameWindow::on_click(Graph_lib::Point p, Graph_lib::Mouse_button button)
{
    if (button != Graph_lib::Mouse_button::Left)
        return;

    auto cell = board_view_.cell_at(p);

    if (cell)
        handle_cell_click(*cell);
}

void GameWindow::update_layout(int w, int h)
{
    int history_width = std::max(200, w / 4);

    int board_area_width = w - history_width;

    int cell_size = std::min(board_area_width, h) / BoardView::board_size;

    int board_pixels = cell_size * BoardView::board_size;


    int x = (board_area_width - board_pixels) / 2;
    int y = (h - board_pixels) / 2;

    board_view_.set_layout(
        Graph_lib::Point{x, y},
        cell_size
    );

    redraw();
}


void GameWindow::select_cell(Coord c)
{
    selected_cell_ = c;
    board_view_.clear_selection();
    board_view_.cell(c).flags.selected = true;

    for (Coord move : game_.legal_moves_from(c))
        board_view_.cell(move).flags.target = true;

}


void GameWindow::clear_selection()
{
    selected_cell_.reset();
    board_view_.clear_selection();
}


void GameWindow::handle_cell_click(Coord c)
{
    if (game_.state().status != GameStatus::InProgress)
        return;

    Figure figure = game_.board().at(c);

    bool own_figure = !figure.is_empty() &&
                      figure.color == game_.state().current_move;

    if (!selected_cell_)
    {
        if (own_figure)
        {
            select_cell(c);
            redraw();
        }

        return;
    }

    if (*selected_cell_ == c)
    {
        clear_selection();
        redraw();
        return;
    }

    Coord from = *selected_cell_;

    MoveResult result = game_.try_move(from, c);

    switch (result.outcome)
    {
    case Outcome::Done:
    case Outcome::Check:
    case Outcome::Checkmate:
    case Outcome::Stalemate:
    case Outcome::Draw:
    {
        clear_selection();

        board_view_.set_last_move(from, c);

        if (result.outcome == Outcome::Check)
            board_view_.set_check(result.check_cell);
        else
            board_view_.set_check(std::nullopt);

        if (result.outcome == Outcome::Checkmate)
            std::cout << "Checkmate\n";

        if (result.outcome == Outcome::Stalemate)
            std::cout << "Stalemate\n";

        if (result.outcome == Outcome::Draw)
            std::cout << "Draw\n";

        redraw();
        break;
    }

    case Outcome::NeedPromotion:
    {
    PromotionDialog dialog{
        Graph_lib::Point{300, 200},
        80,
        game_.state().current_move,
        board_view_.piece_images(),
        true
    };

    dialog.run_modal();

    const auto selected = dialog.selected_figure();

    if (selected)
    {
        switch (*selected)
        {
        case FigureType::Queen:
            std::cout << "Queen\n";
            break;

        case FigureType::Rook:
            std::cout << "Rook\n";
            break;

        case FigureType::Bishop:
            std::cout << "Bishop\n";
            break;

        case FigureType::Knight:
            std::cout << "Knight\n";
            break;

        default:
            break;
        }
    }
    else
    {
        std::cout << "No figure selected\n";
    }

    break;
    }

    case Outcome::Impossible:
        if (own_figure)
            select_cell(c);
        else
            clear_selection();

        redraw();
        break;
    }
}