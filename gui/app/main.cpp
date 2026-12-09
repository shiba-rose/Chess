#include "screens/MainMenu.h"
#include "screens/GameWindow.h"
#include "document_driver.h"
#include "doc-drv-err.h"

#include <cassert>
#include <iostream>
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

    MainMenu menu{Graph_lib::Point{100, 100}, 650, 525,"Chess"};

    while (menu.is_shown())
    {
        Graph_lib::wait_for_event();

        if (menu.play_requested())
        {
            menu.clear_play_request();

            menu.hide_window();

            {
                GameWindow game{Graph_lib::Point{100, 100}, 1000, 700, "Chess",
                    document_driver ? &*document_driver : nullptr};

                while (game.is_shown() && !game.return_requested())
                {
                    Graph_lib::wait_for_event();
                }

                if (!game.return_requested())
                {
                    return 0;
                }

                game.hide_window();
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