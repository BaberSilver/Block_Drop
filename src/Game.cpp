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
        case sf::Keyboard::Key::Enter:  return Action::Confirm;
        case sf::Keyboard::Key::P:      return Action::Pause;
        case sf::Keyboard::Key::Escape: return Action::Back;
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

    sf::RenderWindow window(sf::VideoMode({config::WINDOW_WIDTH, config::WINDOW_HEIGHT}), "Tetris");
    window.setFramerateLimit(config::FRAME_RATE);

    while (window.isOpen()) {
        handleEvents(window);
        update();
        draw(window);
    }
}

void Game::handleEvents(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();
        if (event->is<sf::Event::FocusLost>())
            pause();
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
    switch (state_) {
        case GameState::Menu:
            if (action == Action::Confirm) startNewGame();
            break;
        case GameState::Playing:
            if (action == Action::Pause) pause();
            else if (action == Action::Back) state_ = GameState::Menu;
            else controlPiece(action);
            break;
        case GameState::Paused:
            if (action == Action::Pause) resume();
            else if (action == Action::Back) state_ = GameState::Menu;
            break;
        case GameState::Over:
            if (action == Action::Confirm) startNewGame();
            else if (action == Action::Back) state_ = GameState::Menu;
            break;
    }
}

void Game::controlPiece(Action action) {
    switch (action) {
        case Action::MoveLeft:  board_.tryMove(currentPiece_, -1, 0); break;
        case Action::MoveRight: board_.tryMove(currentPiece_, 1, 0);  break;
        case Action::Rotate:    board_.tryRotate(currentPiece_);      break;
        case Action::SoftDrop:  moveDownOrLock();                     break;
        case Action::HardDrop:  hardDrop();                           break;
        default:                                                      break;
    }
}

void Game::startNewGame() {
    board_ = Board{};
    score_ = Score{};
    nextPiece_ = shapes_.randomPiece();
    state_ = GameState::Playing;
    spawnNextPiece();
    fallClock_.restart();
}

void Game::pause() {
    if (state_ == GameState::Playing) state_ = GameState::Paused;
}

void Game::resume() {
    state_ = GameState::Playing;
    fallClock_.restart();
}

void Game::update() {
    const bool isTimeToFall = fallClock_.getElapsedTime().asSeconds() >= score_.fallDelaySeconds();
    if (state_ != GameState::Playing || !isTimeToFall) return;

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
        state_ = GameState::Over;
        return;
    }

    score_.addClearedLines(board_.clearFullRows());
    spawnNextPiece();
}

void Game::spawnNextPiece() {
    currentPiece_ = nextPiece_;
    if (board_.collides(currentPiece_)) state_ = GameState::Over;
}

void Game::draw(sf::RenderWindow& window) {
    Renderer renderer(window, font_);
    renderer.clear();

    if (state_ == GameState::Menu)
        renderer.drawMenu();
    else
        drawMatch(renderer);

    window.display();
}

void Game::drawMatch(Renderer& renderer) {
    renderer.drawBoard(board_);
    if (state_ != GameState::Over) renderer.drawFallingPiece(currentPiece_);
    renderer.drawNextPiece(nextPiece_);
    renderer.drawScore(score_);

    if (state_ == GameState::Paused) renderer.drawOverlay("PAUSED", "P to resume");
    if (state_ == GameState::Over) renderer.drawOverlay("GAME OVER", "ENTER to restart");
}