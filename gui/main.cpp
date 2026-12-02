#include "MainMenu.h"
#include "GameWindow.h"



int main()
{
    MainMenu menu{
        Graph_lib::Point{100, 100}, 800, 600, "Chess"};

    while (menu.is_shown())
    {
        Graph_lib::wait_for_event();

        if (menu.play_requested())
        {
            menu.clear_play_request();

            menu.hide_window(); 

            GameWindow game{ Graph_lib::Point{100, 100}, 1000, 700, "Chess"};

            while (game.is_shown())
            {
                Graph_lib::wait_for_event();
            }

            return 0;
        }
    }

    return 0;
}