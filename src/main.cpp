#include <filesystem>

#include "Game.h"

int main(int, char* argv[]) {
    const auto executableFolder = std::filesystem::absolute(argv[0]).parent_path();

    Game game;
    if (!game.load(executableFolder / "assets")) return 1;

    game.run();
    return 0;
}
