#pragma once

#include <algorithm>

#include "Config.h"

class Score {
public:
    void addClearedLines(int count) {
        points_ += config::POINTS_FOR_LINES[count] * level();
        lines_ += count;
    }

    int points() const { return points_; }
    int lines() const { return lines_; }
    int level() const { return 1 + lines_ / config::LINES_PER_LEVEL; }

    float fallDelaySeconds() const {
        const float speedup = (level() - 1) * config::FALL_SPEEDUP_PER_LEVEL;
        return std::max(config::MIN_FALL_DELAY_SECONDS,
                        config::START_FALL_DELAY_SECONDS - speedup);
    }

private:
    int points_ = 0;
    int lines_ = 0;
};