#pragma once

#include <array>

#include "Piece.h"

class Board {
public:
    int colorAt(int row, int col) const { return cells_[row][col]; }
    void setColorAt(int row, int col, int color) { cells_[row][col] = color; }
    bool collides(const Piece& piece) const;
    bool tryMove(Piece& piece, int dx, int dy) const;
    bool tryRotate(Piece& piece) const;
    Piece dropped(Piece piece) const;
    bool lock(const Piece& piece);
    int clearFullRows();

private:
    std::array<std::array<int, config::COLS>, config::ROWS> cells_{};

    bool isBlocked(int row, int col) const;
    bool isRowFull(int row) const;
};
