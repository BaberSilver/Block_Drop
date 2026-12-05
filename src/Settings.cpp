#include "Settings.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <string>

#include "Audio.h"
#include "Theme.h"

void Settings::write(std::ostream& output) const {
    output << "musicVolume " << musicVolume << '\n'
           << "effectsVolume " << effectsVolume << '\n'
           << "musicTrack " << musicTrack << '\n'
           << "theme " << theme << '\n'
           << "blockStyle " << blockStyle << '\n'
           << "startLevel " << startLevel << '\n'
           << "ghost " << isGhostVisible << '\n'
           << "mouse " << isMouseEnabled << '\n'
           << "muted " << isMuted << '\n';

    for (std::size_t i = 0; i < ACTION_COUNT; i++)
        output << "key" << i << ' ' << static_cast<int>(controls.keyFor(static_cast<Action>(i))) << '\n';
}

// Unknown names are skipped and out-of-range values are clamped.
void Settings::read(std::istream& input) {
    std::string name;
    int value;
    while (input >> name >> value) {
        const auto within = [value](int lowest, int highest) { return std::clamp(value, lowest, highest); };

        if (name == "musicVolume") musicVolume = within(0, MAX_VOLUME);
        else if (name == "effectsVolume") effectsVolume = within(0, MAX_VOLUME);
        else if (name == "musicTrack") musicTrack = within(0, static_cast<int>(MUSIC_TRACKS.size()) - 1);
        else if (name == "theme") theme = within(0, static_cast<int>(THEMES.size()) - 1);
        else if (name == "blockStyle") blockStyle = within(0, static_cast<int>(BlockStyle::Count) - 1);
        else if (name == "startLevel") startLevel = within(1, config::MAX_START_LEVEL);
        else if (name == "ghost") isGhostVisible = value != 0;
        else if (name == "mouse") isMouseEnabled = value != 0;
        else if (name == "muted") isMuted = value != 0;
        else if (name.size() == 4 && name.compare(0, 3, "key") == 0) {
            const int action = name[3] - '0';
            const bool isValidAction = action >= 0 && action < static_cast<int>(ACTION_COUNT);
            const bool isValidKey = value >= 0 && value < static_cast<int>(sf::Keyboard::KeyCount);
            if (isValidAction && isValidKey)
                controls.bind(static_cast<Action>(action), static_cast<sf::Keyboard::Key>(value));
        }
    }
}
