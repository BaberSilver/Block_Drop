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
        int rotationSize() const {
        const bool usesFullGrid = type == config::I_TYPE || type == config::O_TYPE;
        return usesFullGrid ? config::SHAPE_SIZE : config::SHAPE_SIZE - 1;
    }

    Piece rotatedClockwise() const {
        Piece rotated = *this;
        const int size = rotationSize();
        for (int row = 0; row < size; row++) {
            for (int col = 0; col < size; col++) {
                const int sourceRow = size - 1 - col;
                const int sourceCol = row;
                rotated.cells[row * config::SHAPE_SIZE + col] =
                    cells[sourceRow * config::SHAPE_SIZE + sourceCol];
            }
        }
        return rotated;
    }
};
