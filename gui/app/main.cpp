#include "screens/MainMenu.h"
#include "screens/GameWindow.h"
#include <cassert>
int main()
{
    assert(0);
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
                    "Chess"
                };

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