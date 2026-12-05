#pragma once

#include <array>
#include <string>

#include "Piece.h"

class ShapeLibrary {
public:
    bool load(const std::string& path);
    Piece makePiece(int type) const;
    Piece randomPiece() const;

private:
    std::array<std::array<int, config::SHAPE_CELLS>, config::PIECE_TYPES> shapes_{};
};
