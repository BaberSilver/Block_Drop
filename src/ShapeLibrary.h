#pragma once

#include <array>
#include <filesystem>

#include "Piece.h"

class ShapeLibrary {
public:
    bool load(const std::filesystem::path& path);
    Piece makePiece(int type) const;

private:
    std::array<std::array<int, config::SHAPE_CELLS>, config::PIECE_TYPES> shapes_{};
};
