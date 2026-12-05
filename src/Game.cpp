#include "Game.h"

#include <iostream>
#include <optional>

namespace {

std::optional<Action> toAction(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::Key::Left:   return Action::MoveLeft;
        case sf::Keyboard::Key::Right:  return Action::MoveRight;
        case sf::Keyboard::Key::Up:     return Action::Rotate;
        case sf::Keyboard::Key::Down:   return Action::SoftDrop;
        case sf::Keyboard::Key::Space:  return Action::HardDrop;
        case sf::Keyboard::Key::Enter:  return Action::Confirm;
        case sf::Keyboard::Key::P:      return Action::Pause;
        case sf::Keyboard::Key::Escape: return Action::Back;
        default:                        return std::nullopt;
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

        if (event->is<sf::Event::FocusLost>()) {
            isHardDropHeld_ = false;
            pause();
        }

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
            navigateMenu(action);
            break;
        case GameState::Playing:
            if (action == Action::Pause) pause();
            else if (action == Action::Back) openMenu();
            else controlPiece(action);
            break;
        case GameState::Paused:
            if (action == Action::Pause) resume();
            else if (action == Action::Back) openMenu();
            break;
        case GameState::Over:
            if (action == Action::Confirm) startNewGame();
            else if (action == Action::Back) openMenu();
            break;
    }
}

void Game::navigateMenu(Action action) {
    switch (action) {
        case Action::Rotate:
        case Action::SoftDrop:
            menu_.selectOtherOption();
            break;
        case Action::Confirm:
            if (menu_.selected() == MenuOption::Continue) resume();
            else startNewGame();
            break;
        case Action::Back:
            if (menu_.canContinue()) resume();
            break;
        default:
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
}

void Game::openMenu() {
    const bool hasUnfinishedGame = state_ != GameState::Over;
    menu_.open(hasUnfinishedGame);
    state_ = GameState::Menu;
    fallClock_.stop();
}

void Game::pause() {
    if (state_ != GameState::Playing) return;
    state_ = GameState::Paused;
    fallClock_.stop();
}

void Game::resume() {
    state_ = GameState::Playing;
    fallClock_.start();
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
    currentPiece_ = board_.dropped(currentPiece_);
    lockCurrentPiece();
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
    nextPiece_ = shapes_.randomPiece();
    fallClock_.restart();
    if (board_.collides(currentPiece_)) state_ = GameState::Over;
}

void Game::draw(sf::RenderWindow& window) {
    Renderer renderer(window, font_);
    renderer.clear();

    if (state_ == GameState::Menu)
        renderer.drawMenu(menu_);
    else
        drawMatch(renderer);

    window.display();
}

void Game::drawMatch(Renderer& renderer) {
    renderer.drawBoard(board_);
    if (state_ != GameState::Over) {
        renderer.drawGhostPiece(board_.dropped(currentPiece_));
        renderer.drawFallingPiece(currentPiece_);
    }
    renderer.drawNextPiece(nextPiece_);
    renderer.drawScore(score_);

    if (state_ == GameState::Paused) renderer.drawOverlay("PAUSED", "P resume    ESC menu");
    if (state_ == GameState::Over) renderer.drawOverlay("GAME OVER", "ENTER to restart");
}