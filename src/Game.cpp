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
    const Piece next = shapes_.randomPiece();

    sf::RenderWindow window(sf::VideoMode({config::WINDOW_WIDTH, config::WINDOW_HEIGHT}), "Tetris");
    window.setFramerateLimit(config::FRAME_RATE);

    while (window.isOpen()) {
        handleEvents(window);
        drawGameScreen(window, next);
    }
}

void Game::handleEvents(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();
    }
}

void Game::drawGameScreen(sf::RenderWindow& window, const Piece& next) {
    Renderer renderer(window, font_);
    renderer.clear();
    renderer.drawBoard(board_);
    renderer.drawNextPiece(next);
    window.display();
}
