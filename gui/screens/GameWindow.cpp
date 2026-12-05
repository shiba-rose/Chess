#include "screens/GameWindow.h"

#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"

#include <algorithm>

GameWindow::GameWindow(
    Graph_lib::Point xy,
    int w,
    int h,
    const std::string& title
)
    : Graph_lib::ResizableWindow{
        xy,
        w,
        h,
        title,
        min_window_width,
        min_window_height
    }
{
    set_background_color(theme::game_background_color.as_int());

    attach(back_button_);
    attach(history_view_);
    attach(restart_button_);

    restart_button_.hide();
    update_layout(w, h);
}

void GameWindow::on_resize(int w, int h)
{
    update_layout(w, h);
}

void GameWindow::on_click(
    Graph_lib::Point p,
    Graph_lib::Mouse_button button
)
{
    if (button != Graph_lib::Mouse_button::Left)
        return;

    const std::optional<Coord> cell = board_view_.cell_at(p);
    if (!cell)
        return;

    handle_cell_click(*cell);
    redraw();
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
    // Правая колонка пока отведена под историю; позднее здесь можно разместить
    // отдельную панель взятых фигур.
    const int history_column_width =
        std::max(min_history_column_width, w / history_width_divisor);

    const int board_area_width = w - history_column_width;
    const int available_board_height = h - reserved_bottom_height;

    const int cell_size = std::min(
        board_area_width,
        available_board_height
    ) / BoardView::board_size;

    const int board_pixels = cell_size * BoardView::board_size;
    const int board_x = (board_area_width - board_pixels) / 2;
    const int board_y = (h - board_pixels) / 2;

    board_view_.set_layout(
        Graph_lib::Point{board_x, board_y},
        cell_size
    );

    const int max_history_height =
        h - 2 * history_margin - restart_button_height - restart_button_gap;

    const int history_height = std::min(
        board_pixels * history_height_numerator / history_height_denominator,
        max_history_height
    );

    const int history_x = board_area_width + history_margin;
    const int history_y = board_y + (board_pixels - history_height) / 2;
    const int history_view_width = history_column_width - 2 * history_margin;

    history_view_.set_cell(
        Graph_lib::Point{history_x, history_y},
        history_view_width,
        history_height
    );

    const int restart_x = history_x;
    const int restart_y = history_y + history_height + restart_button_gap;

    restart_button_.move(
        restart_x - restart_button_.loc.x,
        restart_y - restart_button_.loc.y
    );

    // Widget::move() повторно показывает кнопку, поэтому восстанавливаем
    // её видимость в соответствии с состоянием партии.
    if (game_.state().status == GameStatus::InProgress)
        restart_button_.hide();
    else
        restart_button_.show();

    redraw();
}

void GameWindow::select_cell(Coord c)
{
    selected_cell_ = c;
    board_view_.select_cell(c, game_.legal_moves_from(c));
}

void GameWindow::clear_selection()
{
    selected_cell_.reset();
    board_view_.clear_selection();
}

bool GameWindow::is_own_figure(Coord c) const
{
    const Cell cell = game_.board().at(c);

    return !cell.is_empty() &&
           cell.figure.color == game_.state().current_move;
}

void GameWindow::handle_cell_click(Coord c)
{
    if (game_.state().status != GameStatus::InProgress)
        return;

    if (!selected_cell_)
    {
        if (is_own_figure(c))
            select_cell(c);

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

    return false;
}

void GameWindow::handle_move_result(
    Coord from,
    Coord to,
    const MoveResult& result
)
{
    if (is_applied_outcome(result.outcome))
    {
        handle_applied_move(from, to, result);
        return;
    }

    if (result.outcome == Outcome::NeedPromotion)
    {
        const std::optional<FigureType> promotion =
            choose_promotion_figure(to);

        // При закрытии диалога без выбора ход отменяется, а выделение остаётся.
        if (!promotion)
            return;

        const MoveResult promotion_result =
            game_.try_move(from, to, *promotion);

        if (is_applied_outcome(promotion_result.outcome))
            handle_applied_move(from, to, promotion_result);
        else
            clear_selection();

        return;
    }

    if (result.outcome == Outcome::Impossible)
        handle_rejected_move(to);
}

void GameWindow::handle_applied_move(
    Coord from,
    Coord to,
    const MoveResult& result
)
{
    moves_.push_back(game_.history().get_last_move());
    history_view_.scroll_to_end();

    clear_selection();
    board_view_.set_last_move(from, to);

    if (result.outcome == Outcome::Check)
        board_view_.set_check(result.check_cell);
    else
        board_view_.set_check(std::nullopt);

    const bool game_finished =
        result.outcome == Outcome::Checkmate ||
        result.outcome == Outcome::Stalemate ||
        result.outcome == Outcome::Draw;

    if (game_finished)
        restart_button_.show();
}

void GameWindow::handle_rejected_move(Coord to)
{
    if (is_own_figure(to))
        select_cell(to);
    else
        clear_selection();
}

std::optional<FigureType> GameWindow::choose_promotion_figure(
    Coord promotion_cell
)
{
    const Graph_lib::Point window_position = screen_position();
    const Graph_lib::Point cell_position = board_view_.cell_origin(promotion_cell);

    const Graph_lib::Point screen_cell_position{
        window_position.x + cell_position.x,
        window_position.y + cell_position.y
    };

    const Color color = game_.state().current_move;

    PromotionDialog dialog{
        screen_cell_position,
        board_view_.cell_size(),
        color,
        board_view_.piece_images()
    };

    dialog.run_modal();
    return dialog.selected_figure();
}

void GameWindow::restart_game()
{

    game_ = Game{};

    moves_.clear();
    history_view_.scroll_to_end();
    selected_cell_.reset();
    board_view_.clear_marks();

    restart_button_.hide();
    redraw();
}

void GameWindow::back_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Arrow_button>(pw);
    auto& game_window = dynamic_cast<GameWindow&>(button.window());

    game_window.return_requested_ = true;
}

void GameWindow::restart_callback(
    Graph_lib::Address,
    Graph_lib::Address pw
)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);
    auto& game_window = dynamic_cast<GameWindow&>(button.window());

    game_window.restart_game();
}

bool GameWindow::return_requested() const
{
    return return_requested_;
}
