#include <cstdlib>
#include <ctime>

#include "Game.h"

int main() {
    srand(time(0));

    Game game;
    if (!game.loadAssets()) return 1;

    game.run();
    return 0;
}
