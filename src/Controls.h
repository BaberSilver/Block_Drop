#pragma once

#include <array>
#include <optional>
#include <string>

#include <SFML/System/String.hpp>
#include <SFML/Window/Keyboard.hpp>

enum class Action { MoveLeft, MoveRight, Rotate, SoftDrop, HardDrop, Hold, Pause, Count };

constexpr std::size_t ACTION_COUNT = static_cast<std::size_t>(Action::Count);

inline const char* actionName(Action action) {
    constexpr const char* NAMES[ACTION_COUNT] = {"MOVE LEFT", "MOVE RIGHT", "ROTATE",
                                                 "SOFT DROP", "HARD DROP", "HOLD", "PAUSE"};
    return NAMES[static_cast<std::size_t>(action)];
}

inline std::string keyName(sf::Keyboard::Key key) {
    return sf::Keyboard::getDescription(sf::Keyboard::delocalize(key)).toAnsiString();
}

// Which key triggers each action. No two actions ever share a key.
class Controls {
public:
    static bool isReserved(sf::Keyboard::Key key) {
        return key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::Enter
            || key == sf::Keyboard::Key::M;
    }

    sf::Keyboard::Key keyFor(Action action) const { return keys_[static_cast<std::size_t>(action)]; }

    std::optional<Action> actionFor(sf::Keyboard::Key key) const {
        for (std::size_t i = 0; i < ACTION_COUNT; i++)
            if (keys_[i] == key) return static_cast<Action>(i);
        return std::nullopt;
    }

    void bind(Action action, sf::Keyboard::Key key) {
        if (key == sf::Keyboard::Key::Unknown || isReserved(key)) return;
        if (const std::optional<Action> previousOwner = actionFor(key))
            keys_[static_cast<std::size_t>(*previousOwner)] = keyFor(action);
        keys_[static_cast<std::size_t>(action)] = key;
    }

private:
    std::array<sf::Keyboard::Key, ACTION_COUNT> keys_ = {
        sf::Keyboard::Key::Left,  sf::Keyboard::Key::Right, sf::Keyboard::Key::Up,
        sf::Keyboard::Key::Down,  sf::Keyboard::Key::Space, sf::Keyboard::Key::C,
        sf::Keyboard::Key::P};
};
