#include "Game.h"

#include <iostream>
#include <string>

bool Game::load(const std::filesystem::path& assetsFolder) {
    if (!shapes_.load(assetsFolder / "shapes.txt")) return false;

    if (!font_.openFromFile(assetsFolder / "Orbitron-Bold.ttf")) {
        std::cout << "Error loading font" << std::endl;
        return false;
    }
    if (!icon_.loadFromFile(assetsFolder / "icon.png")) {
        std::cout << "Error loading icon" << std::endl;
        return false;
    }
    if (!audio_.load(assetsFolder)) return false;

    storage_.open(assetsFolder.parent_path());
    storage_.loadSettings(settings_);
    audio_.apply(settings_);

    fallClock_.reset();
    storage_.loadMatch(match_);
    showMainMenu();
    return true;
}

void Game::run() {
    sf::RenderWindow window(sf::VideoMode({config::WINDOW_WIDTH, config::WINDOW_HEIGHT}), "Block Drop",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(config::FRAME_RATE);
    window.setIcon(icon_);

    while (window.isOpen()) {
        handleEvents(window);
        if (isQuitRequested_) window.close();
        if (!window.isOpen()) break;

        update();
        draw(window);
    }
    saveMatch();
}

void Game::startNewGame() {
    match_.start(settings_.startLevel);
    state_ = GameState::Playing;
    fallClock_.restart();
    audio_.restartMusic();
    saveMatch();
}

void Game::openMenu() {
    fallClock_.stop();
    saveMatch();
    showMainMenu();
}

void Game::pause() {
    if (state_ != GameState::Playing) return;
    state_ = GameState::Paused;
    fallClock_.stop();
    audio_.pauseMusic();
    saveMatch();
}

void Game::resume() {
    state_ = GameState::Playing;
    fallClock_.start();
    audio_.resumeMusic();
}

void Game::endGame() {
    state_ = GameState::Over;
    audio_.stopMusic();
    audio_.play(SoundEffect::GameOver);
    storage_.removeMatch();
}

void Game::saveMatch() const {
    if (match_.isInProgress()) storage_.saveMatch(match_);
}

void Game::update() {
    if (state_ != GameState::Playing) return;
    if (fallClock_.getElapsedTime().asSeconds() < match_.score().fallDelaySeconds()) return;

    finishTurn(match_.stepDown());
    fallClock_.restart();
}

void Game::perform(Action action) {
    switch (action) {
        case Action::MoveLeft:
            if (match_.move(-1)) audio_.play(SoundEffect::Move);
            break;
        case Action::MoveRight:
            if (match_.move(1)) audio_.play(SoundEffect::Move);
            break;
        case Action::Rotate:
            if (match_.rotate()) audio_.play(SoundEffect::Rotate);
            break;
        case Action::SoftDrop:
            finishTurn(match_.stepDown());
            break;
        case Action::HardDrop:
            audio_.play(SoundEffect::Drop);
            finishTurn(match_.hardDrop());
            break;
        case Action::Hold:
            holdPiece();
            break;
        case Action::Pause:
            pause();
            break;
        case Action::Count:
            break;
    }
}

void Game::holdPiece() {
    if (!match_.hold()) return;

    audio_.play(SoundEffect::Rotate);
    fallClock_.restart();
    if (match_.isOver())
        endGame();
    else
        saveMatch();
}

void Game::finishTurn(const TurnResult& result) {
    if (!result.hasLocked) return;

    fallClock_.restart();
    if (result.clearedRows > 0) audio_.play(SoundEffect::Clear);

    if (match_.isOver())
        endGame();
    else
        saveMatch();
}

void Game::draw(sf::RenderWindow& window) {
    Renderer renderer(window, font_, THEMES[settings_.theme],
                      static_cast<BlockStyle>(settings_.blockStyle));
    renderer.clear();

    switch (state_) {
        case GameState::Menu:
            renderer.drawMenu(menu_, "ARROWS or MOUSE to choose     ENTER or CLICK to select");
            break;
        case GameState::Options:
            renderer.drawMenu(menu_, "LEFT / RIGHT or MOUSE BUTTONS to change     ESC back");
            renderer.drawBlockSamples();
            break;
        case GameState::Keys:
            renderer.drawMenu(menu_, "SELECT an action, then press its new key     ESC back");
            break;
        default:
            drawMatch(renderer);
            break;
    }

    window.display();
}

void Game::drawMatch(Renderer& renderer) {
    const std::string holdKey = keyName(settings_.controls.keyFor(Action::Hold));
    const std::string pauseKey = keyName(settings_.controls.keyFor(Action::Pause));

    renderer.drawBoard(match_.board());
    if (state_ != GameState::Over) {
        if (settings_.isGhostVisible) renderer.drawGhostPiece(match_.ghostPiece());
        renderer.drawFallingPiece(match_.currentPiece());
    }
    renderer.drawNextPiece(match_.nextPiece());
    renderer.drawHeldPiece(match_.heldPiece(), holdKey);
    renderer.drawScore(match_.score());

    if (state_ == GameState::Paused) renderer.drawOverlay("PAUSED", pauseKey + " resume    ESC menu");
    if (state_ == GameState::Over) renderer.drawOverlay("GAME OVER", "ENTER restart    ESC menu");
}
