#pragma once

#include <filesystem>
#include <optional>
#include <set>

#include <SFML/Graphics.hpp>

#include "Audio.h"
#include "Match.h"
#include "Menu.h"
#include "Renderer.h"
#include "Settings.h"
#include "ShapeLibrary.h"
#include "Storage.h"

enum class GameState { Menu, Options, Keys, Playing, Paused, Over };

class Game {
public:
    bool load(const std::filesystem::path& assetsFolder);
    void run();

private:
    ShapeLibrary shapes_;
    Match match_{shapes_};
    Audio audio_;
    Storage storage_;
    Settings settings_;
    Menu menu_;
    sf::Font font_;
    sf::Image icon_;
    sf::Clock fallClock_;
    GameState state_ = GameState::Menu;
    std::optional<Action> awaitingKey_;
    std::set<sf::Keyboard::Key> heldKeys_;
    bool isQuitRequested_ = false;

    // Game.cpp: the flow of a match
    void startNewGame();
    void openMenu();
    void pause();
    void resume();
    void endGame();
    void saveMatch() const;
    void update();
    void perform(Action action);
    void holdPiece();
    void finishTurn(const TurnResult& result);
    void draw(sf::RenderWindow& window);
    void drawMatch(Renderer& renderer);

    // GameInput.cpp: keyboard and mouse
    void handleEvents(sf::RenderWindow& window);
    void handleKeyPress(sf::Keyboard::Key key, bool isRepeat);
    void handleMatchKey(sf::Keyboard::Key key, bool isRepeat);
    void handleMouseMove(sf::Vector2f position);
    void handleMouseClick(sf::Mouse::Button button, sf::Vector2f position);
    void handleMatchClick(sf::Mouse::Button button, sf::Vector2f position);
    void handleMouseWheel(float delta);

    // GameMenus.cpp: menus and settings
    bool isShowingMenu() const;
    void showMainMenu();
    void showOptions();
    void showKeys();
    void refreshMenu();
    void handleMenuKey(sf::Keyboard::Key key, bool isRepeat);
    void handleMenuClick(sf::Mouse::Button button, sf::Vector2f position);
    void activateSelected(int direction);
    void goBack();
    void bindAwaitedKey(sf::Keyboard::Key key);
    void applySettings();
};
