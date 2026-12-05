#pragma once

#include <filesystem>

#include "Match.h"
#include "Settings.h"

// Keeps settings and the unfinished match in the user's data folder.
class Storage {
public:
    void open(const std::filesystem::path& fallbackFolder);

    void loadSettings(Settings& settings) const;
    void saveSettings(const Settings& settings) const;

    bool loadMatch(Match& match) const;
    void saveMatch(const Match& match) const;
    void removeMatch() const;

private:
    std::filesystem::path folder_;
};
