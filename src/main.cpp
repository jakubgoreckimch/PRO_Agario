#include <ctime>
#include "game.h"


int main()
{
    srand(static_cast<unsigned>(time(0)));

    //init game objects
    Game game;

    //game loop

    while(game.running())
    {
        //update
        game.update();

        //render
        game.render();
    }


    return 0;
}