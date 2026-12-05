#include "Game.h"

#include <iostream>
#include <optional>

#include "Renderer.h"

namespace {

std::optional<Action> toAction(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Key::Left:  return Action::MoveLeft;
        case sf::Keyboard::Key::Right: return Action::MoveRight;
        case sf::Keyboard::Key::Up:    return Action::Rotate;
        case sf::Keyboard::Key::Down:  return Action::SoftDrop;
        case sf::Keyboard::Key::Space: return Action::HardDrop;
        default:                       return std::nullopt;
    }
}

}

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

        if (const auto* pressed = event->getIf<sf::Event::KeyPressed>())
            handleKeyPress(pressed->code);

        if (const auto* released = event->getIf<sf::Event::KeyReleased>()) {
            if (toAction(released->code) == Action::HardDrop)
                isHardDropHeld_ = false;
        }
    }
}

void Game::handleKeyPress(sf::Keyboard::Key key) {
    const std::optional<Action> action = toAction(key);
    if (!action) return;

    const bool isRepeatedHardDrop = action == Action::HardDrop && isHardDropHeld_;
    if (isRepeatedHardDrop) return;

    if (action == Action::HardDrop) isHardDropHeld_ = true;
    perform(*action);
}

void Game::perform(Action action) {
    if (isOver_) return;

    switch (action) {
        case Action::MoveLeft:  board_.tryMove(currentPiece_, -1, 0); break;
        case Action::MoveRight: board_.tryMove(currentPiece_, 1, 0);  break;
        case Action::Rotate:    board_.tryRotate(currentPiece_);      break;
        case Action::SoftDrop:  moveDownOrLock();                     break;
        case Action::HardDrop:  hardDrop();                           break;
    }
}

void Game::update() {
    const bool isTimeToFall = fallClock_.getElapsedTime().asSeconds() >= score_.fallDelaySeconds();
    if (isOver_ || !isTimeToFall) return;

    moveDownOrLock();
    fallClock_.restart();
}

void Game::moveDownOrLock() {
    if (!board_.tryMove(currentPiece_, 0, 1))
        lockCurrentPiece();
}

void Game::hardDrop() {
    while (board_.tryMove(currentPiece_, 0, 1)) {}
    lockCurrentPiece();
    fallClock_.restart();
}

void Game::lockCurrentPiece() {
    if (!board_.lock(currentPiece_)) {
        isOver_ = true;
        return;
    }

    score_.addClearedLines(board_.clearFullRows());
    spawnNextPiece();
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
    renderer.drawScore(score_);
    window.display();
}