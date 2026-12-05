#pragma once

#include <array>

#include "Config.h"

struct Piece {
    int type;
    std::array<int, config::SHAPE_CELLS> cells;
    int x, y;

    bool isFilled(int row, int col) const {
        return cells[row * config::SHAPE_SIZE + col] != 0;
    }
};
