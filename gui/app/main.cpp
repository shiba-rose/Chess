
#include "screens/MainMenu.h"
#include "screens/GameWindow.h"
#include "screens/LoadWindow.h"

#include "document_driver.h"
#include "doc-drv-err.h"

#include <iostream>
#include <utility>

int main()
try
{
    std::optional<DocumentDriver> document_driver;

    try
    {
        document_driver.emplace("saves");
    }
    catch (const DocError& e)
    {
        std::cerr << e.what() << '\n';
    }

    MainMenu menu{
        Graph_lib::Point{100, 100},
        650,
        525,
        "Chess"
    };

    while (menu.is_shown())
    {
        Graph_lib::wait_for_event();

        if (menu.play_requested())
        {
            menu.clear_play_request();
            menu.hide_window();

            {
                GameWindow game{
                    Graph_lib::Point{100, 100},
                    1000,
                    700,
                    "Chess",
                    document_driver ? &*document_driver : nullptr
                };

                while (game.is_shown() && !game.return_requested())
                {
                    Graph_lib::wait_for_event();
                }

                if (!game.return_requested())
                    return 0;

                game.hide_window();
            }

            menu.show_window();
        }

        if (menu.load_requested())
        {
            menu.clear_load_request();
            menu.hide_window();

            if (!document_driver)
            {
                std::cerr << "DocumentDriver is not available\n";
                menu.show_window();
                continue;
            }

            {
                LoadWindow load_window{
                    Graph_lib::Point{100, 100},
                    650,
                    525,
                    "Load game",
                    *document_driver
                };

                while (load_window.is_shown())
                {
                    Graph_lib::wait_for_event();
                }

                if (load_window.load_requested())
                {
                    const std::size_t index = *load_window.load_index();

                    GameWindow game{
                        Graph_lib::Point{100, 100},
                        1000,
                        700,
                        "Chess",
                        &*document_driver
                    };

                    Game loaded_game = document_driver->get_game(index);

                    const auto times = document_driver->slots()[index].get_time();

                    game.load_game(std::move(loaded_game), times[0], times[1],index);

                    while (game.is_shown() && !game.return_requested())
                    {
                        Graph_lib::wait_for_event();
                    }

                    if (!game.return_requested())
                        return 0;

                    game.hide_window();
                }
            }

            menu.show_window();
        }
    }

    return 0;
}
catch (std::exception& e)
{
    std::cerr << "Exception: " << e.what() << std::endl;
    return 1;
}
