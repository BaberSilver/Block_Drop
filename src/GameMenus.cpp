#include "Game.h"

#include "Menus.h"

namespace {

bool isAdjustable(Command command) {
    switch (command) {
        case Command::MusicVolume:
        case Command::EffectsVolume:
        case Command::MusicTrack:
        case Command::Theme:
        case Command::BlockStyle:
        case Command::Ghost:
        case Command::StartLevel:
        case Command::Mouse:
            return true;
        default:
            return false;
    }
}

}

bool Game::isShowingMenu() const {
    return state_ == GameState::Menu || state_ == GameState::Options || state_ == GameState::Keys;
}

void Game::showMainMenu() {
    menu_ = makeMainMenu(match_.isInProgress());
    state_ = GameState::Menu;
    audio_.pauseMusic();
}

void Game::showOptions() {
    menu_ = makeOptionsMenu(settings_);
    state_ = GameState::Options;
    audio_.resumeMusic();
}

void Game::showKeys() {
    menu_ = makeControlsMenu(settings_.controls, awaitingKey_);
    state_ = GameState::Keys;
}

void Game::refreshMenu() {
    const std::size_t selected = menu_.selectedIndex();
    if (state_ == GameState::Options)
        menu_ = makeOptionsMenu(settings_);
    else if (state_ == GameState::Keys)
        menu_ = makeControlsMenu(settings_.controls, awaitingKey_);
    else
        return;
    menu_.select(selected);
}

void Game::handleMenuKey(sf::Keyboard::Key key, bool isRepeat) {
    const bool canAdjust = isAdjustable(menu_.selected().command);

    if (key == sf::Keyboard::Key::Up) menu_.moveSelection(-1);
    else if (key == sf::Keyboard::Key::Down) menu_.moveSelection(1);
    else if (key == sf::Keyboard::Key::Left && canAdjust) activateSelected(-1);
    else if (key == sf::Keyboard::Key::Right && canAdjust) activateSelected(1);
    else if (key == sf::Keyboard::Key::Enter && !isRepeat) activateSelected(1);
    else if (key == sf::Keyboard::Key::Escape && !isRepeat) goBack();
}

void Game::handleMenuClick(sf::Mouse::Button button, sf::Vector2f position) {
    if (awaitingKey_) {
        awaitingKey_.reset();
        refreshMenu();
        return;
    }

    const auto row = menu_.rowAt(position.y);
    if (!row) return;
    menu_.select(*row);

    if (button == sf::Mouse::Button::Left)
        activateSelected(1);
    else if (button == sf::Mouse::Button::Right && isAdjustable(menu_.selected().command))
        activateSelected(-1);
}

void Game::activateSelected(int direction) {
    const MenuItem item = menu_.selected();

    switch (item.command) {
        case Command::Continue:     resume(); break;
        case Command::NewGame:      startNewGame(); break;
        case Command::OpenOptions:  showOptions(); break;
        case Command::Quit:         isQuitRequested_ = true; break;
        case Command::OpenControls: showKeys(); break;
        case Command::Back:         goBack(); break;
        case Command::BindKey:
            awaitingKey_ = item.action;
            refreshMenu();
            break;
        case Command::ResetControls:
            settings_.controls = Controls{};
            applySettings();
            break;
        default:
            adjustSetting(settings_, item.command, direction);
            applySettings();
            break;
    }
}

void Game::goBack() {
    if (state_ == GameState::Keys)
        showOptions();
    else if (state_ == GameState::Options)
        showMainMenu();
    else if (match_.isInProgress())
        resume();
}

void Game::bindAwaitedKey(sf::Keyboard::Key key) {
    const bool isCancel = key == sf::Keyboard::Key::Escape;
    if (!isCancel && (Controls::isReserved(key) || key == sf::Keyboard::Key::Unknown)) return;

    if (!isCancel) settings_.controls.bind(*awaitingKey_, key);
    awaitingKey_.reset();
    applySettings();
}

void Game::applySettings() {
    audio_.apply(settings_);
    if (state_ == GameState::Options) audio_.resumeMusic();
    storage_.saveSettings(settings_);
    refreshMenu();
}
