#include "MainMenu.h"
#include "GameWindow.h"




#include "MainMenu.h"
#include "GameWindow.h"

int main()
{
    MainMenu menu{
        Graph_lib::Point{100, 100},
        800,
        600,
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

                // Если окно закрыли крестиком — завершаем программу.
                if (!game.return_requested())
                {
                    return 0;
                }

                // Если нажали кнопку возврата — закрываем игровое окно.
                game.hide_window();
            }

            // Игровое окно уничтожено. Возвращаем меню.
            menu.show_window();
        }
    }

    return 0;
}
