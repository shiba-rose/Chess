#include "screens/GameWindow.h"
#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"

#include <iostream>
#include <algorithm>


GameWindow::GameWindow(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::ResizableWindow{xy, w, h, title, 800, 600},
    back_button_{Graph_lib::Point{10, -5}, 40, 40, back_callback, theme::background_color}
{
    set_background_color(theme::game_background_color.as_int());
    attach(back_button_);
    attach(history_view_);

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
        

     std::optional<Coord> cell = board_view_.cell_at(p);
    if (cell)
    {
        handle_cell_click(*cell);
        redraw();
    }
}

void GameWindow::on_scroll(Graph_lib::Point p, int dy)
{
    if (!history_view_.contains(p))
        return;

    history_view_.scroll(dy);
    redraw();
}

void GameWindow::update_layout(int w, int h)
{
    int history_width = std::max(200, w / 4);

    int board_area_width = w - history_width;

    int cell_size = std::min(board_area_width, h - 80) / BoardView::board_size;

    int board_pixels = cell_size * BoardView::board_size;


    int x = (board_area_width - board_pixels) / 2;
    int y = (h - board_pixels) / 2;

    board_view_.set_layout(
        Graph_lib::Point{x, y},
        cell_size
    );

    const int history_margin = 10;

    history_view_.set_rect(
        Graph_lib::Point{board_area_width, y},
        history_width - history_margin,
        board_pixels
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

    Figure figure = game_.board().at(c).figure;

    bool own_figure = figure.type != FigureType::None &&
                      figure.color == game_.state().current_move;

    if (!selected_cell_)
    {
        if (own_figure)
        {
            select_cell(c);
        }

        return;
    }

    if (*selected_cell_ == c)
    {
        clear_selection();
        return;
    }

    Coord from = *selected_cell_;

    MoveResult result = game_.try_move(from, c);

    handle_move_result(from, c, result);
}

void GameWindow::handle_move_result(
    Coord from,
    Coord to,
    const MoveResult& result,
    bool promotion_retry)
{
    switch (result.outcome) {

    case Outcome::Done:
    case Outcome::Check:
    case Outcome::Checkmate:
    case Outcome::Stalemate:
    case Outcome::Draw:
    {
        moves_.push_back(game_.history().get_last_move());
        history_view_.scroll_to_end();

        clear_selection();


        board_view_.set_last_move(from, to);

        if (result.outcome == Outcome::Check) {
            board_view_.set_check(result.check_cell);
        }
        else {
            board_view_.set_check(std::nullopt);
        }

         if (result.outcome == Outcome::Checkmate)
            std::cout << "Checkmate\n";

        if (result.outcome == Outcome::Stalemate)
            std::cout << "Stalemate\n";

        if (result.outcome == Outcome::Draw)
            std::cout << "Draw\n";

        break;
    }

    case Outcome::NeedPromotion:
    {
        const int cell_size = board_view_.cell_size();

        const Graph_lib::Point cell_position = board_view_.cell_origin(to);

        const Graph_lib::Point window_position = screen_position();

        Graph_lib::Point dialog_position{
            window_position.x + cell_position.x,
            window_position.y + cell_position.y
        };

        const Color color = game_.state().current_move;

        // Белые выбирают фигуру сверху вниз.
        // Чёрные — снизу вверх.
        const bool grow_down = color == Color::White;

        if (!grow_down) {
            dialog_position.y -= cell_size * 3;
        }

        PromotionDialog dialog{
            dialog_position,
            cell_size,
            color,
            board_view_.piece_images(),
            grow_down
        };

        // Ждём выбора фигуры или закрытия диалога.
        dialog.run_modal();

        const std::optional<FigureType> selected =
            dialog.selected_figure();


        if (!selected) {
            break;
        }

        MoveResult promotion_result =
            game_.try_move(from, to, *selected);


        handle_move_result(from, to, promotion_result, true);

        break;
    }

    case Outcome::Impossible:
    {
        if (promotion_retry) {
            clear_selection();
            break;
        }

        Figure figure = game_.board().at(to).figure;

        const bool own_figure =
            figure.type != FigureType::None &&
            figure.color == game_.state().current_move;

        if (own_figure) {
            select_cell(to);
        }
        else {
            clear_selection();
        }

        break;
    }
    }
}

void GameWindow::back_callback(Graph_lib::Address, Graph_lib::Address pw)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Arrow_button>(pw);

    auto& game_window = dynamic_cast<GameWindow&>(button.window());

    game_window.return_requested_ = true;
}

bool GameWindow::return_requested() const
{
    return return_requested_;
}