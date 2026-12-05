#pragma once

#include <SFML/Graphics.hpp>

#include "Board.h"
#include "ShapeLibrary.h"

class Game {
public:
    bool loadAssets();
    void run();

private:
    ShapeLibrary shapes_;
    Board board_;
    sf::Font font_;

    void handleEvents(sf::RenderWindow& window);
    void drawGameScreen(sf::RenderWindow& window, const Piece& next);
};
