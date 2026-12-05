#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

#include "Board.h"
#include "Menu.h"
#include "Renderer.h"
#include "Score.h"
#include "ShapeLibrary.h"

enum class Action { MoveLeft, MoveRight, Rotate, SoftDrop, HardDrop, Confirm, Pause, Back };
enum class GameState { Menu, Playing, Paused, Over };

class Game {
public:
    bool loadAssets();
    void run();

private:
    ShapeLibrary shapes_;
    Board board_;
    Score score_;
    Menu menu_;
    sf::Font font_;
    Piece currentPiece_{};
    Piece nextPiece_{};
    sf::Clock fallClock_;
    GameState state_ = GameState::Menu;
    bool isHardDropHeld_ = false;

    void handleEvents(sf::RenderWindow& window);
    void handleKeyPress(sf::Keyboard::Key key);
    void perform(Action action);
    void navigateMenu(Action action);
    void controlPiece(Action action);

    void startNewGame();
    void openMenu();
    void pause();
    void resume();

    void update();
    void moveDownOrLock();
    void hardDrop();
    void lockCurrentPiece();
    void spawnNextPiece();

    void draw(sf::RenderWindow& window);
    void drawMatch(Renderer& renderer);
};