#include "ShapeLibrary.h"

#include <cstdlib>
#include <fstream>
#include <iostream>

namespace {

const std::string NAMES = "IOTSZJL";

bool readCells(std::istream& input, std::array<int, config::SHAPE_CELLS>& cells) {
    for (int row = 0; row < config::SHAPE_SIZE; row++) {
        std::string line;
        if (!(input >> line) || line.size() != config::SHAPE_SIZE) return false;

        for (int col = 0; col < config::SHAPE_SIZE; col++)
            cells[row * config::SHAPE_SIZE + col] = (line[col] == '1');
    }
    return true;
}

}

bool ShapeLibrary::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        std::cout << "Error opening " << path << std::endl;
        return false;
    }

    std::array<bool, config::PIECE_TYPES> loaded{};
    std::string name;
    while (file >> name) {
        const auto index = NAMES.find(name);
        const bool isKnownName = name.size() == 1 && index != std::string::npos;
        if (!isKnownName || !readCells(file, shapes_[index])) {
            std::cout << "Invalid shape in " << path << std::endl;
            return false;
        }
        loaded[index] = true;
    }

    for (bool isLoaded : loaded) {
        if (!isLoaded) {
            std::cout << "Missing shape in " << path << std::endl;
            return false;
        }
    }
    return true;
}

Piece ShapeLibrary::makePiece(int type) const {
    return {type, shapes_[type - 1], config::SPAWN_X, config::SPAWN_Y};
}

Piece ShapeLibrary::randomPiece() const {
    const int type = std::rand() % config::PIECE_TYPES + 1;
    return makePiece(type);
}
