#pragma once

#include <algorithm>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

#include "Config.h"

// Deals all seven pieces in random order before any of them repeats.
class PieceBag {
public:
    int drawType() {
        if (types_.empty()) refill();
        const int type = types_.back();
        types_.pop_back();
        return type;
    }

    void reset() { types_.clear(); }
    const std::vector<int>& remaining() const { return types_; }
    void restore(std::vector<int> types) { types_ = std::move(types); }

private:
    std::mt19937 randomEngine_{std::random_device{}()};
    std::vector<int> types_;

    void refill() {
        types_.resize(config::PIECE_TYPES);
        std::iota(types_.begin(), types_.end(), 1);
        std::shuffle(types_.begin(), types_.end(), randomEngine_);
    }
};
