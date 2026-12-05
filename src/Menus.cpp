#include "Menus.h"

#include <algorithm>
#include <string>

#include "Audio.h"
#include "Theme.h"

namespace {

constexpr float MAIN_TOP = 240.f;
constexpr float MAIN_SPACING = 55.f;
constexpr float OPTIONS_TOP = 120.f;
constexpr float OPTIONS_SPACING = 40.f;

std::string onOff(bool isOn) {
    return isOn ? "ON" : "OFF";
}

int cycle(int value, int direction, int count) {
    return (value + direction + count) % count;
}

int stepVolume(int volume, int direction) {
    return std::clamp(volume + direction * VOLUME_STEP, 0, MAX_VOLUME);
}

}

Menu makeMainMenu(bool canContinue) {
    std::vector<MenuItem> items;
    if (canContinue) items.push_back({Command::Continue, "CONTINUE"});
    items.push_back({Command::NewGame, "NEW GAME"});
    items.push_back({Command::OpenOptions, "OPTIONS"});
    items.push_back({Command::Quit, "QUIT"});
    return Menu("BLOCK DROP", items, MAIN_TOP, MAIN_SPACING);
}

Menu makeOptionsMenu(const Settings& settings) {
    return Menu("OPTIONS", {
        {Command::MusicVolume, "MUSIC VOLUME  " + std::to_string(settings.musicVolume)},
        {Command::EffectsVolume, "EFFECTS VOLUME  " + std::to_string(settings.effectsVolume)},
        {Command::MusicTrack, std::string("MUSIC  ") + MUSIC_TRACKS[settings.musicTrack].name},
        {Command::Theme, std::string("THEME  ") + THEMES[settings.theme].name},
        {Command::BlockStyle, std::string("BLOCKS  ") + BLOCK_STYLE_NAMES[settings.blockStyle]},
        {Command::Ghost, "GHOST PIECE  " + onOff(settings.isGhostVisible)},
        {Command::StartLevel, "START LEVEL  " + std::to_string(settings.startLevel)},
        {Command::Mouse, "MOUSE PLAY  " + onOff(settings.isMouseEnabled)},
        {Command::OpenControls, "CHANGE KEYS"},
        {Command::Back, "BACK"},
    }, OPTIONS_TOP, OPTIONS_SPACING);
}

Menu makeControlsMenu(const Controls& controls, std::optional<Action> awaitingKey) {
    std::vector<MenuItem> items;
    for (std::size_t i = 0; i < ACTION_COUNT; i++) {
        const Action action = static_cast<Action>(i);
        const std::string key = awaitingKey == action ? "PRESS A KEY" : keyName(controls.keyFor(action));
        items.push_back({Command::BindKey, std::string(actionName(action)) + "  " + key, action});
    }
    items.push_back({Command::ResetControls, "RESET KEYS"});
    items.push_back({Command::Back, "BACK"});
    return Menu("KEYS", items, OPTIONS_TOP, OPTIONS_SPACING);
}

void adjustSetting(Settings& settings, Command command, int direction) {
    switch (command) {
        case Command::MusicVolume:
            settings.musicVolume = stepVolume(settings.musicVolume, direction);
            break;
        case Command::EffectsVolume:
            settings.effectsVolume = stepVolume(settings.effectsVolume, direction);
            break;
        case Command::MusicTrack:
            settings.musicTrack = cycle(settings.musicTrack, direction, MUSIC_TRACKS.size());
            break;
        case Command::Theme:
            settings.theme = cycle(settings.theme, direction, THEMES.size());
            break;
        case Command::BlockStyle:
            settings.blockStyle = cycle(settings.blockStyle, direction, static_cast<int>(BlockStyle::Count));
            break;
        case Command::StartLevel:
            settings.startLevel = 1 + cycle(settings.startLevel - 1, direction, config::MAX_START_LEVEL);
            break;
        case Command::Ghost:
            settings.isGhostVisible = !settings.isGhostVisible;
            break;
        case Command::Mouse:
            settings.isMouseEnabled = !settings.isMouseEnabled;
            break;
        default:
            break;
    }
}
