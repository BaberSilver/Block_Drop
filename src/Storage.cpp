#include "Storage.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <system_error>

namespace {

constexpr const char* APP_FOLDER = "Tetris_SFML";
constexpr const char* SETTINGS_FILE = "settings.txt";
constexpr const char* MATCH_FILE = "savegame.txt";

std::filesystem::path userDataFolder(const std::filesystem::path& fallback) {
#ifdef _WIN32
    if (const char* appData = std::getenv("APPDATA"))
        return std::filesystem::path(appData) / APP_FOLDER;
#else
    if (const char* dataHome = std::getenv("XDG_DATA_HOME"); dataHome && *dataHome)
        return std::filesystem::path(dataHome) / APP_FOLDER;
    if (const char* home = std::getenv("HOME"))
        return std::filesystem::path(home) / ".local" / "share" / APP_FOLDER;
#endif
    return fallback;
}

// Writes a temporary file first, so an interrupted save cannot damage the old one.
template <typename Writer>
void writeSafely(const std::filesystem::path& path, Writer write) {
    std::filesystem::path temporary = path;
    temporary += ".tmp";
    {
        std::ofstream output(temporary);
        write(output);
        if (!output.flush()) {
            std::cout << "Could not save " << path << std::endl;
            return;
        }
    }
    std::error_code error;
    std::filesystem::rename(temporary, path, error);
    if (error) std::cout << "Could not save " << path << ": " << error.message() << std::endl;
}

}

void Storage::open(const std::filesystem::path& fallbackFolder) {
    folder_ = userDataFolder(fallbackFolder);
    std::error_code error;
    std::filesystem::create_directories(folder_, error);
}

void Storage::loadSettings(Settings& settings) const {
    std::ifstream input(folder_ / SETTINGS_FILE);
    if (input) settings.read(input);
}

void Storage::saveSettings(const Settings& settings) const {
    writeSafely(folder_ / SETTINGS_FILE, [&](std::ostream& output) { settings.write(output); });
}

bool Storage::loadMatch(Match& match) const {
    std::ifstream input(folder_ / MATCH_FILE);
    return input && match.read(input);
}

void Storage::saveMatch(const Match& match) const {
    writeSafely(folder_ / MATCH_FILE, [&](std::ostream& output) { match.write(output); });
}

void Storage::removeMatch() const {
    std::error_code error;
    std::filesystem::remove(folder_ / MATCH_FILE, error);
}
