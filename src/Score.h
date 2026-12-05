#pragma once

#include <algorithm>

#include "Config.h"

class Score {
public:
    explicit Score(int startLevel = 1, int points = 0, int lines = 0)
        : startLevel_(startLevel), points_(points), lines_(lines) {}

    void addClearedLines(int count) {
        points_ += config::POINTS_FOR_LINES[count] * level();
        lines_ += count;
    }

    int points() const { return points_; }
    int lines() const { return lines_; }
    int startLevel() const { return startLevel_; }
    int level() const { return startLevel_ + lines_ / config::LINES_PER_LEVEL; }

    float fallDelaySeconds() const {
        const float speedup = (level() - 1) * config::FALL_SPEEDUP_PER_LEVEL;
        return std::max(config::MIN_FALL_DELAY_SECONDS,
                        config::START_FALL_DELAY_SECONDS - speedup);
    }

private:
    int startLevel_;
    int points_;
    int lines_;
};
