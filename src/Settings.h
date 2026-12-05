#pragma once

#include <iosfwd>

#include "Controls.h"

constexpr int VOLUME_STEP = 10;
constexpr int MAX_VOLUME = 100;

struct Settings {
    int musicVolume = 40;
    int effectsVolume = 80;
    int musicTrack = 0;
    int theme = 0;
    int blockStyle = 1;
    int startLevel = 1;
    bool isGhostVisible = true;
    bool isMouseEnabled = false;
    bool isMuted = false;
    Controls controls;

    void write(std::ostream& output) const;
    void read(std::istream& input);
};
