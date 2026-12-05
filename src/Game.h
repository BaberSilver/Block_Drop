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
    Piece currentPiece_{};
    Piece nextPiece_{};
    sf::Clock fallClock_;
    bool isOver_ = false;

    void handleEvents(sf::RenderWindow& window);
    void update();
    void moveDownOrLock();
    void spawnNextPiece();
    void drawGameScreen(sf::RenderWindow& window);
};
