#include "Match.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace {

const std::string SAVE_HEADER = "TETRIS-SAVE-1";

bool readNumber(std::istream& input, int& value, int lowest, int highest) {
    return (input >> value) && value >= lowest && value <= highest;
}

int doubledCenterColumn(const Piece& piece) {
    int leftmost = config::SHAPE_SIZE;
    int rightmost = 0;
    for (int row = 0; row < config::SHAPE_SIZE; row++) {
        for (int col = 0; col < config::SHAPE_SIZE; col++) {
            if (!piece.isFilled(row, col)) continue;
            leftmost = std::min(leftmost, col);
            rightmost = std::max(rightmost, col);
        }
    }
    return 2 * piece.x + leftmost + rightmost;
}

}

void Match::start(int startLevel) {
    board_ = Board{};
    score_ = Score{startLevel};
    bag_.reset();
    heldType_ = 0;
    isStarted_ = true;
    isOver_ = false;
    nextPiece_ = takeFromBag();
    spawnNextPiece();
}

bool Match::move(int dx) {
    return board_.tryMove(currentPiece_, dx, 0);
}

bool Match::moveTowardsColumn(int column) {
    bool hasMoved = false;
    for (int step = 0; step < config::COLS; step++) {
        const int distance = 2 * column - doubledCenterColumn(currentPiece_);
        if (distance > -2 && distance < 2) break;
        if (!move(distance > 0 ? 1 : -1)) break;
        hasMoved = true;
    }
    return hasMoved;
}

bool Match::rotate() {
    return board_.tryRotate(currentPiece_);
}

bool Match::hold() {
    if (!canHold_) return false;

    const int releasedType = heldType_;
    heldType_ = currentPiece_.type;
    if (releasedType == 0)
        spawnNextPiece();
    else
        enter(shapes_->makePiece(releasedType));

    canHold_ = false;
    return true;
}

TurnResult Match::stepDown() {
    if (board_.tryMove(currentPiece_, 0, 1)) return {};
    return lockCurrentPiece();
}

TurnResult Match::hardDrop() {
    currentPiece_ = board_.dropped(currentPiece_);
    return lockCurrentPiece();
}

std::optional<Piece> Match::heldPiece() const {
    if (heldType_ == 0) return std::nullopt;
    return shapes_->makePiece(heldType_);
}

TurnResult Match::lockCurrentPiece() {
    TurnResult result;
    result.hasLocked = true;
    if (!board_.lock(currentPiece_)) {
        isOver_ = true;
        return result;
    }

    result.clearedRows = board_.clearFullRows();
    score_.addClearedLines(result.clearedRows);
    spawnNextPiece();
    return result;
}

void Match::spawnNextPiece() {
    const Piece incoming = nextPiece_;
    nextPiece_ = takeFromBag();
    canHold_ = true;
    enter(incoming);
}

void Match::enter(const Piece& piece) {
    currentPiece_ = piece;
    isOver_ = board_.collides(currentPiece_);
}

Piece Match::takeFromBag() {
    return shapes_->makePiece(bag_.drawType());
}

void Match::write(std::ostream& output) const {
    output << SAVE_HEADER << '\n';
    output << score_.startLevel() << ' ' << score_.points() << ' ' << score_.lines() << '\n';
    output << heldType_ << ' ' << canHold_ << ' ' << nextPiece_.type << '\n';

    output << bag_.remaining().size();
    for (int type : bag_.remaining()) output << ' ' << type;
    output << '\n';

    output << currentPiece_.type << ' ' << currentPiece_.x << ' ' << currentPiece_.y;
    for (int cell : currentPiece_.cells) output << ' ' << cell;
    output << '\n';

    for (int row = 0; row < config::ROWS; row++) {
        for (int col = 0; col < config::COLS; col++) output << board_.colorAt(row, col) << ' ';
        output << '\n';
    }
}

bool Match::read(std::istream& input) {
    std::string header;
    if (!(input >> header) || header != SAVE_HEADER) return false;

    constexpr int LARGEST = 1000000000;
    int startLevel, points, lines, heldType, canHold, nextType, bagSize;
    const bool hasSummary = readNumber(input, startLevel, 1, config::MAX_START_LEVEL)
        && readNumber(input, points, 0, LARGEST)
        && readNumber(input, lines, 0, LARGEST)
        && readNumber(input, heldType, 0, config::PIECE_TYPES)
        && readNumber(input, canHold, 0, 1)
        && readNumber(input, nextType, 1, config::PIECE_TYPES)
        && readNumber(input, bagSize, 0, config::PIECE_TYPES);
    if (!hasSummary) return false;

    std::vector<int> bagTypes(bagSize);
    for (int& type : bagTypes)
        if (!readNumber(input, type, 1, config::PIECE_TYPES)) return false;

    Piece current{};
    const bool hasPiece = readNumber(input, current.type, 1, config::PIECE_TYPES)
        && readNumber(input, current.x, -config::SHAPE_SIZE, config::COLS)
        && readNumber(input, current.y, -config::SHAPE_SIZE, config::ROWS);
    if (!hasPiece) return false;
    for (int& cell : current.cells)
        if (!readNumber(input, cell, 0, 1)) return false;

    Board board;
    for (int row = 0; row < config::ROWS; row++) {
        for (int col = 0; col < config::COLS; col++) {
            int color;
            if (!readNumber(input, color, 0, config::PIECE_TYPES)) return false;
            board.setColorAt(row, col, color);
        }
    }
    if (board.collides(current)) return false;

    board_ = board;
    score_ = Score{startLevel, points, lines};
    bag_.restore(bagTypes);
    currentPiece_ = current;
    nextPiece_ = shapes_->makePiece(nextType);
    heldType_ = heldType;
    canHold_ = canHold == 1;
    isStarted_ = true;
    isOver_ = false;
    return true;
}
