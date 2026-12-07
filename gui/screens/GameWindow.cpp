#include <iostream>
#include <algorithm>
#include <stdexcept>

#include "screens/GameWindow.h"
#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"
#include "theme/SizeConstans.h"



using namespace theme::game_window;

GameWindow::GameWindow(Graph_lib::Point xy, int w, int h, const std::string& title)
    : Graph_lib::ResizableWindow{xy, w, h, title, minimum_window_width, minimum_window_height},
    back_button_{Graph_lib::Point{back_button_x,back_button_y}, 
        back_button_width, back_button_height, back_callback, background_color}
{
    set_background_color(game_background_color.as_int());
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
    const int history_width = std::max(minimum_history_width, w / history_width_divisor);

    int board_area_width = w - history_width;

    const int cell_size = std::min(board_area_width,h - vertical_layout_reserve) / BoardView::board_size;

    int board_pixels = cell_size * BoardView::board_size;

    int x = (board_area_width - board_pixels) / 2;
    int y = (h - board_pixels) / 2;

    board_view_.set_layout(Graph_lib::Point{x, y}, cell_size);

    history_view_.set_cell(Graph_lib::Point{board_area_width, y},
        history_width - history_margin,board_pixels);

    redraw();
}


void GameWindow::select_cell(Coord c)
{
    selected_cell_ = c;

    const std::vector<Coord> legal_moves =
        game_.legal_moves_from(c);

    board_view_.select_cell(c, legal_moves);

}


void GameWindow::clear_selection()
{
    selected_cell_.reset();
    board_view_.clear_selection();
}

bool GameWindow::is_own_figure(Coord c) const
{
    const Figure figure = game_.board().at(c).figure;

    return figure.type != FigureType::None &&
           figure.color == game_.state().current_move;
}

void GameWindow::handle_cell_click(Coord c)
{
    if (game_.state().status != GameStatus::InProgress)
    {
        return;
    }

    if (!selected_cell_)
    {
        if (is_own_figure(c))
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

    const Coord from = *selected_cell_;

    const MoveResult result = game_.try_move(from, c);

    handle_move_result(from, c, result);
}

bool GameWindow::is_applied_outcome(Outcome outcome)
{
    switch (outcome)
    {
    case Outcome::Done:
    case Outcome::Check:
    case Outcome::Checkmate:
    case Outcome::Stalemate:
    case Outcome::Draw:
        return true;

    case Outcome::NeedPromotion:
    case Outcome::Impossible:
        return false;
    }

    throw std::logic_error{"Unknown move outcome"};
}


void GameWindow::handle_move_result(Coord from, Coord to, const MoveResult& result)
{
    if (is_applied_outcome(result.outcome))
    {
        handle_applied_move(from, to, result);
        return;
    }

    if (result.outcome == Outcome::NeedPromotion)
    {
        const std::optional<FigureType> selected_figure =
            ask_promotion_figure(to);

        // Если диалог закрыли без выбора, оставляем выделение.
        if (!selected_figure)
        {
            return;
        }

        const MoveResult promotion_result = game_.try_move(from, to, *selected_figure);

        if (is_applied_outcome(promotion_result.outcome))
        {
            handle_applied_move(from, to, promotion_result);
        }

        else
        {
            clear_selection();
        }

        return;
    }

    if (result.outcome == Outcome::Impossible)
    {
        handle_rejected_move(to);
    }
}


std::optional<FigureType> GameWindow::ask_promotion_figure(Coord c)
{
    const int cell_size = board_view_.cell_size();

    const Graph_lib::Point cell_position = board_view_.cell_origin(c);
    const Graph_lib::Point window_position = screen_position();

    const Graph_lib::Point screen_cell_position{ window_position.x + cell_position.x,
        window_position.y + cell_position.y};

    const Color color = game_.state().current_move;

    PromotionDialog dialog{screen_cell_position, cell_size, color, &board_view_.piece_images()};

    dialog.run_modal();

    return dialog.selected_figure();
}



void GameWindow::handle_applied_move(Coord from, Coord to, const MoveResult& result)
{
    moves_.push_back(game_.history().get_last_move());
    history_view_.scroll_to_end();

    clear_selection();

    board_view_.set_last_move(from, to);

    if (result.outcome == Outcome::Check)
    {
        board_view_.set_check(result.check_cell);
    }
    else
    {
        board_view_.set_check(std::nullopt);
    }

    // TODO: перенести отображение результата партии
    if (result.outcome == Outcome::Checkmate)
    {
        std::cout << "Checkmate\n";
    }
    else if (result.outcome == Outcome::Stalemate)
    {
        std::cout << "Stalemate\n";
    }
    else if (result.outcome == Outcome::Draw)
    {
        std::cout << "Draw\n";
    }
}

void GameWindow::handle_rejected_move(Coord c)
{
    if (is_own_figure(c))
    {
        select_cell(c);
    }
    else
    {
        clear_selection();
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