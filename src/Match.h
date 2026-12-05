#pragma once

#include <iosfwd>
#include <optional>

#include "Board.h"
#include "PieceBag.h"
#include "Score.h"
#include "ShapeLibrary.h"

struct TurnResult {
    bool hasLocked = false;
    int clearedRows = 0;
};

// The rules and state of one game, independent of input, sound and drawing.
class Match {
public:
    explicit Match(const ShapeLibrary& shapes) : shapes_(&shapes) {}

    void start(int startLevel);

    bool move(int dx);
    bool moveTowardsColumn(int column);
    bool rotate();
    bool hold();
    TurnResult stepDown();
    TurnResult hardDrop();

    bool isOver() const { return isOver_; }
    bool isInProgress() const { return isStarted_ && !isOver_; }

    const Board& board() const { return board_; }
    const Score& score() const { return score_; }
    const Piece& currentPiece() const { return currentPiece_; }
    const Piece& nextPiece() const { return nextPiece_; }
    Piece ghostPiece() const { return board_.dropped(currentPiece_); }
    std::optional<Piece> heldPiece() const;

    void write(std::ostream& output) const;
    bool read(std::istream& input);

private:
    const ShapeLibrary* shapes_;
    PieceBag bag_;
    Board board_;
    Score score_;
    Piece currentPiece_{};
    Piece nextPiece_{};
    int heldType_ = 0;
    bool canHold_ = true;
    bool isStarted_ = false;
    bool isOver_ = false;

    TurnResult lockCurrentPiece();
    void spawnNextPiece();
    void enter(const Piece& piece);
    Piece takeFromBag();
};
