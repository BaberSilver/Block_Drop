#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

#include "Board.h"
#include "ShapeLibrary.h"
#include "Score.h"

enum class Action { MoveLeft, MoveRight, Rotate, SoftDrop, HardDrop };

class Game {
public:
    bool loadAssets();
    void run();

private:
    ShapeLibrary shapes_;
    Board board_;
    Score score_;
    sf::Font font_;
    Piece currentPiece_{};
    Piece nextPiece_{};
    sf::Clock fallClock_;
    bool isOver_ = false;
    bool isHardDropHeld_ = false;

    void handleEvents(sf::RenderWindow& window);
    void handleKeyPress(sf::Keyboard::Key key);
    void perform(Action action);

    void update();
    void moveDownOrLock();
    void hardDrop();
    void lockCurrentPiece();
    void spawnNextPiece();

    void drawGameScreen(sf::RenderWindow& window);
};
