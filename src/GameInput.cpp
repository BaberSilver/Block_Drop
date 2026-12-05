#include "Game.h"

namespace {

bool isOverBoard(sf::Vector2f position) {
    return position.x >= config::BOARD_X
        && position.x < config::BOARD_X + config::COLS * config::CELL;
}

bool isOncePerPress(Action action) {
    return action == Action::HardDrop || action == Action::Hold || action == Action::Pause;
}

}

void Game::handleEvents(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (event->is<sf::Event::FocusLost>()) {
            heldKeys_.clear();
            pause();
        }

        if (const auto* pressed = event->getIf<sf::Event::KeyPressed>()) {
            const bool isRepeat = !heldKeys_.insert(pressed->code).second;
            handleKeyPress(pressed->code, isRepeat);
        }

        if (const auto* released = event->getIf<sf::Event::KeyReleased>())
            heldKeys_.erase(released->code);

        if (const auto* moved = event->getIf<sf::Event::MouseMoved>())
            handleMouseMove(window.mapPixelToCoords(moved->position));

        if (const auto* clicked = event->getIf<sf::Event::MouseButtonPressed>())
            handleMouseClick(clicked->button, window.mapPixelToCoords(clicked->position));

        if (const auto* scrolled = event->getIf<sf::Event::MouseWheelScrolled>())
            handleMouseWheel(scrolled->delta);
    }
}

void Game::handleKeyPress(sf::Keyboard::Key key, bool isRepeat) {
    if (awaitingKey_) {
        if (!isRepeat) bindAwaitedKey(key);
        return;
    }

    if (key == sf::Keyboard::Key::M) {
        if (!isRepeat) {
            settings_.isMuted = !settings_.isMuted;
            applySettings();
        }
        return;
    }

    if (isShowingMenu())
        handleMenuKey(key, isRepeat);
    else if (state_ != GameState::Over)
        handleMatchKey(key, isRepeat);
    else if (key == sf::Keyboard::Key::Enter && !isRepeat)
        startNewGame();
    else if (key == sf::Keyboard::Key::Escape)
        openMenu();
}

void Game::handleMatchKey(sf::Keyboard::Key key, bool isRepeat) {
    if (key == sf::Keyboard::Key::Escape) {
        openMenu();
        return;
    }

    const std::optional<Action> action = settings_.controls.actionFor(key);
    if (!action || (isRepeat && isOncePerPress(*action))) return;

    if (state_ == GameState::Playing)
        perform(*action);
    else if (*action == Action::Pause)
        resume();
}

void Game::handleMouseMove(sf::Vector2f position) {
    if (isShowingMenu()) {
        if (!awaitingKey_) {
            if (const auto row = menu_.rowAt(position.y)) menu_.select(*row);
        }
        return;
    }

    const bool isSteering = state_ == GameState::Playing && settings_.isMouseEnabled;
    if (!isSteering || !isOverBoard(position)) return;

    const int column = static_cast<int>((position.x - config::BOARD_X) / config::CELL);
    if (match_.moveTowardsColumn(column)) audio_.play(SoundEffect::Move);
}

void Game::handleMouseClick(sf::Mouse::Button button, sf::Vector2f position) {
    if (isShowingMenu())
        handleMenuClick(button, position);
    else
        handleMatchClick(button, position);
}

// While playing: left drops, right rotates, middle holds, left outside the board pauses.
void Game::handleMatchClick(sf::Mouse::Button button, sf::Vector2f position) {
    const bool isLeft = button == sf::Mouse::Button::Left;
    const bool isRight = button == sf::Mouse::Button::Right;

    if (state_ == GameState::Paused) {
        if (isLeft) resume();
        else if (isRight) openMenu();
    } else if (state_ == GameState::Over) {
        if (isLeft) startNewGame();
        else if (isRight) openMenu();
    } else if (settings_.isMouseEnabled) {
        if (isLeft) perform(isOverBoard(position) ? Action::HardDrop : Action::Pause);
        else if (isRight) perform(Action::Rotate);
        else if (button == sf::Mouse::Button::Middle) perform(Action::Hold);
    }
}

void Game::handleMouseWheel(float delta) {
    if (isShowingMenu()) {
        if (!awaitingKey_) menu_.moveSelection(delta > 0 ? -1 : 1);
    } else if (state_ == GameState::Playing && settings_.isMouseEnabled && delta < 0) {
        perform(Action::SoftDrop);
    }
}
