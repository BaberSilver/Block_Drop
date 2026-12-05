#include "Game.h"

#include <iostream>
#include <optional>

#include "Renderer.h"

bool Game::loadAssets() {
    if (!shapes_.load(ASSET_DIR "shapes.txt")) return false;

    if (!font_.openFromFile(ASSET_DIR "Orbitron-Bold.ttf")) {
        std::cout << "Error loading font" << std::endl;
        return false;
    }
    return true;
}

void Game::run() {
    nextPiece_ = shapes_.randomPiece();
    spawnNextPiece();

    sf::RenderWindow window(sf::VideoMode({config::WINDOW_WIDTH, config::WINDOW_HEIGHT}), "Tetris");
    window.setFramerateLimit(config::FRAME_RATE);

    fallClock_.restart();
    while (window.isOpen()) {
        handleEvents(window);
        update();
        drawGameScreen(window);
    }
}

void Game::handleEvents(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();
    }
}

void Game::update() {
    const bool isTimeToFall = fallClock_.getElapsedTime().asSeconds() >= config::FALL_DELAY_SECONDS;
    if (isOver_ || !isTimeToFall) return;

    moveDownOrLock();
    fallClock_.restart();
}

void Game::moveDownOrLock() {
    if (board_.tryMove(currentPiece_, 0, 1)) return;

    if (board_.lock(currentPiece_))
        spawnNextPiece();
    else
        isOver_ = true;
}

void Game::spawnNextPiece() {
    currentPiece_ = nextPiece_;
    nextPiece_ = shapes_.randomPiece();
    isOver_ = board_.collides(currentPiece_);
}

void Game::drawGameScreen(sf::RenderWindow& window) {
    Renderer renderer(window, font_);
    renderer.clear();
    renderer.drawBoard(board_);
    if (!isOver_) renderer.drawFallingPiece(currentPiece_);
    renderer.drawNextPiece(nextPiece_);
    window.display();
}