#include <iostream>
#include <algorithm>
#include <stdexcept>

#include "screens/GameWindow.h"
#include "dialogs/PromotionDialog.h"
#include "theme/Colors.h"
#include "theme/SizeConstans.h"
#include "theme/SizeRatios.h"
#include "theme/Font.h"
#include "document_driver.h"
#include "doc-drv-err.h"
#include "dialogs/SaveNameDialog.h"
#include "dialogs/MessageDialog.h"

using namespace theme;



GameWindow::GameWindow(Graph_lib::Point xy, int w, int h,
    const std::string& title, DocumentDriver* document_driver)
    : Graph_lib::ResizableWindow{
        xy,
        w,
        h,
        title,
        game_window::minimum_window_width,
        game_window::minimum_window_height
    },

    back_button_{
        Graph_lib::Point{game_window::back_button_x, game_window::back_button_y},
        game_window::back_button_width,
        game_window::back_button_height,
        back_callback,
        game_window::back_button_color
    },

    clock_timer_{
        timer::clock_tick_seconds,
        clock_callback,
        this
    },

    new_game_button_{
        Graph_lib::Point{750, 650},
        game_window::new_game_button_width,
        game_window::new_game_button_height,
        "Новая игра",
        new_game_callback,
        theme::main_menu::button_primary_color,
        theme::main_menu::button_primary_text,
        theme::main_menu::button_primary_pressed,
        theme::main_menu::button_font,
        theme::main_menu::button_font_size
    },

    document_driver_{document_driver},

    save_button_{
        Graph_lib::Point{
            game_window::back_button_x + game_window::back_button_width + 10,
            game_window::back_button_y + 10
        },
        game_window::back_button_width + 50,
        game_window::back_button_height - 10,
        "Сохранить",
        save_callback,
        theme::main_menu::button_primary_color,
        theme::main_menu::button_primary_text,
        theme::main_menu::button_primary_pressed,
        theme::main_menu::button_font,
        theme::main_menu::button_font_size
}

    
{
    set_background_color(game_background_color.as_int());

    attach(back_button_);

    attach(history_view_);

    attach(white_clock_view_);
    attach(black_clock_view_);

    attach(white_captured_view_);
    attach(black_captured_view_);

    attach(new_game_button_);

    attach(save_button_);

    update_layout(w, h);

    last_tick_ = Clock::now();
    update_clock_views();
    clock_timer_.start();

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
    const int history_width = std::max(game_window::minimum_history_width,
         w / game_window::history_width_divisor);

    int board_area_width = w - history_width;

    const int board_available_width = board_area_width -
        captured::column_count * (captured::column_width + captured::board_column_gap);

    const int cell_size = std::min(board_available_width, h - game_window::vertical_layout_reserve)
        / BoardView::board_size;

    int board_pixels = cell_size * BoardView::board_size;

    int x = (board_area_width - board_pixels) / 2;
    int y = (h - board_pixels) / 2;

    const int captured_piece_size =
        std::min(captured::column_width - 2 * captured::piece_horizontal_padding,
        static_cast<int>(cell_size * captured::piece_size_percent));

    const Graph_lib::Point history_origin{board_area_width - game_window::history_left_extension,
        y + history::vertical_margin};

    const int history_panel_width = history_width - game_window::history_margin +
        game_window::history_left_extension;

    const int history_panel_height = board_pixels - 2 * history::vertical_margin -
        game_window::new_game_button_height - game_window::new_game_button_gap;

    const int button_x = history_origin.x + (history_panel_width - game_window::new_game_button_width) / 2;

    const int button_y = history_origin.y + history_panel_height + game_window::new_game_button_gap;

    const int save_button_x =back_button_.loc.x + back_button_.width + 20;

    const int save_button_y = back_button_.loc.y + 10;

    board_view_.set_layout(Graph_lib::Point{x, y}, cell_size);

    white_captured_view_.set_layout({x + board_pixels + captured::board_column_gap, y},
        captured::column_width, captured_piece_size, board_pixels, false);

    black_captured_view_.set_layout({x - captured::column_width - captured::board_column_gap, y},
        captured::column_width, captured_piece_size, board_pixels, true);

    white_clock_view_.set_rect({x + board_pixels - timer::clock_width,
        y + board_pixels + timer::clock_gap}, timer::clock_width, timer::clock_height);

    black_clock_view_.set_rect({x + board_pixels - timer::clock_width,
        y - timer::clock_gap - timer::clock_height}, timer::clock_width, timer::clock_height);

    history_view_.set_cell(history_origin, history_panel_width, history_panel_height);
    
    new_game_button_.move(button_x - new_game_button_.loc.x,button_y - new_game_button_.loc.y);

    save_button_.move(save_button_x - save_button_.loc.x, save_button_y - save_button_.loc.y);

    redraw();
}


void GameWindow::select_cell(Coord c)
{
    selected_cell_ = c;

    const std::vector<Coord> legal_moves = game_.legal_moves_from(c);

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

    return figure.type != FigureType::None && figure.color == game_.state().current_move;
}

void GameWindow::handle_cell_click(Coord c)
{
    if (is_game_over())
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
        const std::optional<FigureType> selected_figure = ask_promotion_figure(to);

        // Если диалог закрыли без выбора, оставляем выделение.
        if (!selected_figure || is_game_over())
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
    const MoveRec& move = game_.history().get_last_move();

    history_entries_.push_back({move.figure.color, move, false});

    history_view_.scroll_to_end();
    history_view_.set_current_move(game_.state().current_move);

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

using Clock = std::chrono::steady_clock;
Clock::duration& GameWindow::time_of(Color color)
{
    if (color == Color::White)
    {
        return white_time_;
    }

    return black_time_;
}

void GameWindow::update_clock()
{
    auto now = Clock::now();
    Clock::duration elapsed = now - last_tick_;
    last_tick_ = now;

    if (is_game_over())
    {
        return;
    }

    Clock::duration& remaining = time_of(game_.state().current_move);

    remaining -= elapsed;

    if (remaining < Clock::duration::zero())
    {
        remaining = Clock::duration::zero();
    }

    if (remaining == Clock::duration::zero())
    {
        time_loser_ = game_.state().current_move;

        history_entries_.push_back({*time_loser_, std::nullopt, true});
        clear_selection();
        
        std::cout << "Stalemate\n";
    }
}

void GameWindow::clock_callback(void* data)
{
    GameWindow* window = static_cast<GameWindow*>(data);

    window->update_clock();
    window->update_clock_views();
    window->redraw();
}

void GameWindow::update_clock_views()
{
    white_clock_view_.set_seconds(static_cast<int>(std::chrono::ceil<std::chrono::seconds>(white_time_).count()));
    black_clock_view_.set_seconds(static_cast<int>(std::chrono::ceil<std::chrono::seconds>(black_time_).count()));

    white_clock_view_.set_active(!is_game_over() &&  game_.state().current_move == Color::White);
    black_clock_view_.set_active(!is_game_over() &&game_.state().current_move == Color::Black);
}

bool GameWindow::is_game_over() const
{
    return game_.state().status != GameStatus::InProgress || time_loser_.has_value();
}

void GameWindow::new_game_callback(Graph_lib::Address, Graph_lib::Address pw)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);

    auto& window = dynamic_cast<GameWindow&>(button.window());

    window.start_new_game();
}


void GameWindow::start_new_game()
{
    clock_timer_.stop();

    game_ = Game{};

    history_entries_.clear();

    history_view_.scroll_to_end();
    history_view_.set_current_move(Color::White);

    clear_selection();
    board_view_.clear_marks();

    white_time_ = timer::initial_time;
    black_time_ = timer::initial_time;

    time_loser_.reset();

    last_tick_ = Clock::now();

    update_clock_views();

    current_slot_.reset();

    clock_timer_.start();

    redraw();
}

void GameWindow::save_callback(Graph_lib::Address, Graph_lib::Address pw)
{
    auto& button = Graph_lib::reference_to<Graph_lib::Styled_button>(pw);
    auto& window = dynamic_cast<GameWindow&>(button.window());

    window.save_game();
}


void GameWindow::save_game()
{
    if (!document_driver_)
        return;

    clock_timer_.stop();

    update_clock();
    update_clock_views();

    try
    {
        if (!current_slot_)
        {
            const Graph_lib::Point window_position = screen_position();

            SaveNameDialog dialog{
                Graph_lib::Point{
                    window_position.x + 100,
                    window_position.y + 100
                }
            };

            const std::optional<std::string> name = dialog.run();

            if (name)
            {
                const double white_seconds =
                    std::chrono::duration<double>(white_time_).count();

                const double black_seconds =
                    std::chrono::duration<double>(black_time_).count();

                document_driver_->new_save_game(
                    game_,
                    *name,
                    white_seconds,
                    black_seconds
                );

                current_slot_ = document_driver_->count_slots() - 1;

                show_message("Игра сохранена");
            }
        }
        else
        {
            const double white_seconds =
                std::chrono::duration<double>(white_time_).count();

            const double black_seconds =
                std::chrono::duration<double>(black_time_).count();

            document_driver_->rec_game(
                *current_slot_,
                game_,
                white_seconds,
                black_seconds
            );

            show_message("Игра сохранена");
        }
    }
    catch (const DocError& e)
    {
        show_message(e.what());
    }

    last_tick_ = Clock::now();

    if (!is_game_over())
        clock_timer_.start();

    update_clock_views();
    redraw();
}


void GameWindow::show_message(const std::string& message)
{
    const Graph_lib::Point window_position = screen_position();

    MessageDialog dialog{
        Graph_lib::Point{
            window_position.x + 100,
            window_position.y + 100
        },
        message
    };

    dialog.run();
}

void GameWindow::load_game(
    Game game,
    double white_seconds,
    double black_seconds,
    std::size_t slot_index
)
{
    clock_timer_.stop();

    // Восстанавливаем игру на месте.
    game_ = std::move(game);

    // Восстанавливаем историю.
    history_entries_.clear();

    const auto& moves = game_.history().moves();

    for (const MoveRec& move : moves)
    {
        history_entries_.push_back({
            move.figure.color,
            move,
            false
        });
    }

    // Сбрасываем выделение и старые подсветки.
    clear_selection();
    board_view_.clear_marks();

    // Восстанавливаем подсветку последнего хода.
    if (!moves.empty())
    {
        const MoveRec& last_move = moves.back();

        board_view_.set_last_move(
            last_move.from,
            last_move.to
        );

        // Проверяем, был ли шах или мат.
        const bool is_check =
            last_move.status_1 == MoveStatus::Check ||
            last_move.status_2 == MoveStatus::Check ||
            last_move.status_1 == MoveStatus::Checkmate ||
            last_move.status_2 == MoveStatus::Checkmate;

        if (is_check)
        {
            // Король стороны, которая должна ходить.
            const Color checked_color = game_.state().current_move;

            for (int row = 0; row < 8; ++row)
            {
                for (int col = 0; col < 8; ++col)
                {
                    const Coord coord{row, col};
                    const Figure figure = game_.board().at(coord).figure;

                    if (figure.type == FigureType::King &&
                        figure.color == checked_color)
                    {
                        board_view_.set_check(coord);
                        break;
                    }
                }
            }
        }
    }

    // Восстанавливаем положение истории.
    history_view_.set_current_move(game_.state().current_move);
    history_view_.scroll_to_end();

    // Восстанавливаем время.
    white_time_ = std::chrono::duration_cast<Clock::duration>(
        std::chrono::duration<double>{white_seconds}
    );

    black_time_ = std::chrono::duration_cast<Clock::duration>(
        std::chrono::duration<double>{black_seconds}
    );

    time_loser_.reset();

    if (white_time_ == Clock::duration::zero())
    {
        time_loser_ = Color::White;
    }
    else if (black_time_ == Clock::duration::zero())
    {
        time_loser_ = Color::Black;
    }

    if (time_loser_)
    {
        history_entries_.push_back({
            *time_loser_,
            std::nullopt,
            true
        });
    }

    current_slot_ = slot_index;

    // Обновляем время последнего тика.
    last_tick_ = Clock::now();

    update_clock_views();

    // Запускаем часы только если партия продолжается.
    if (!is_game_over())
    {
        clock_timer_.start();
    }

    redraw();
}