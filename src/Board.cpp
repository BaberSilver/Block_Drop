#include "Board.h"

bool Board::collides(const Piece& piece) const {
    for (int row = 0; row < config::SHAPE_SIZE; row++)
        for (int col = 0; col < config::SHAPE_SIZE; col++)
            if (piece.isFilled(row, col) && isBlocked(piece.y + row, piece.x + col))
                return true;
    return false;
}

bool Board::isBlocked(int row, int col) const {
    const bool hitsWall = col < 0 || col >= config::COLS;
    const bool hitsFloor = row >= config::ROWS;
    if (hitsWall || hitsFloor) return true;

    const bool isAboveBoard = row < 0;
    return !isAboveBoard && cells_[row][col] != 0;
}

bool Board::tryMove(Piece& piece, int dx, int dy) const {
    Piece moved = piece;
    moved.x += dx;
    moved.y += dy;
    if (collides(moved)) return false;
    piece = moved;
    return true;
}

bool Board::tryRotate(Piece& piece) const {
    constexpr std::array<int, 5> wallKicks = {0, -1, 1, -2, 2};
    const Piece rotated = piece.rotatedClockwise();

    for (int shift : wallKicks) {
        Piece candidate = rotated;
        candidate.x += shift;
        if (!collides(candidate)) {
            piece = candidate;
            return true;
        }
    }
    return false;
}

Piece Board::dropped(Piece piece) const {
    while (tryMove(piece, 0, 1)) {}
    return piece;
}

bool Board::lock(const Piece& piece) {
    bool fitsInside = true;
    for (int row = 0; row < config::SHAPE_SIZE; row++) {
        for (int col = 0; col < config::SHAPE_SIZE; col++) {
            if (!piece.isFilled(row, col)) continue;

            const int boardRow = piece.y + row;
            if (boardRow < 0)
                fitsInside = false;
            else
                cells_[boardRow][piece.x + col] = piece.type;
        }
    }
    return fitsInside;
}

int Board::clearFullRows() {
    int targetRow = config::ROWS - 1;
    for (int sourceRow = config::ROWS - 1; sourceRow >= 0; sourceRow--) {
        if (!isRowFull(sourceRow))
            cells_[targetRow--] = cells_[sourceRow];
    }

    const int clearedCount = targetRow + 1;
    while (targetRow >= 0)
        cells_[targetRow--].fill(0);
    return clearedCount;
}

bool Board::isRowFull(int row) const {
    for (int cell : cells_[row])
        if (cell == 0) return false;
    return true;
}