#include "Renderer.h"

#include <algorithm>
#include <array>

namespace {

const std::array<sf::Color, config::PIECE_TYPES + 1> COLORS = {
    sf::Color(28, 30, 48),
    sf::Color(0, 220, 255),
    sf::Color(255, 220, 0),
    sf::Color(180, 80, 255),
    sf::Color(60, 220, 90),
    sf::Color(240, 60, 70),
    sf::Color(60, 110, 255),
    sf::Color(255, 150, 30)
};

const sf::Color BACKGROUND(12, 12, 24);
const sf::Color BORDER(0, 220, 255);
constexpr float BORDER_THICKNESS = 3.f;
constexpr float CELL_GAP = 1.f;
constexpr unsigned LABEL_SIZE = 18;
constexpr unsigned VALUE_SIZE = 28;

sf::Vector2f cellPosition(sf::Vector2f origin, int row, int col) {
    return {origin.x + col * config::CELL, origin.y + row * config::CELL};
}

}

Renderer::Renderer(sf::RenderWindow& window, const sf::Font& font)
    : window_(window), font_(font) {}

void Renderer::clear() {
    window_.clear(BACKGROUND);
}

void Renderer::drawBoard(const Board& board) {
    drawBorder();

    const sf::Vector2f origin(config::BOARD_X, config::BOARD_Y);
    for (int row = 0; row < config::ROWS; row++)
        for (int col = 0; col < config::COLS; col++)
            drawCell(cellPosition(origin, row, col), board.colorAt(row, col));
}

void Renderer::drawFallingPiece(const Piece& piece) {
    const sf::Vector2f boardOrigin(config::BOARD_X, config::BOARD_Y);
    const sf::Vector2f pieceOrigin = cellPosition(boardOrigin, piece.y, piece.x);
    const int firstVisibleRow = std::max(0, -piece.y);
    drawShape(piece, pieceOrigin, firstVisibleRow);
}

void Renderer::drawNextPiece(const Piece& piece) {
    drawText("NEXT", LABEL_SIZE, {config::NEXT_X, config::NEXT_LABEL_Y});
    drawShape(piece, {config::NEXT_X, config::NEXT_PIECE_Y}, 0);
}

void Renderer::drawScore(const Score& score) {
    drawStat("SCORE", score.points(), config::STATS_Y);
    drawStat("LEVEL", score.level(), config::STATS_Y + config::STATS_SPACING);
    drawStat("LINES", score.lines(), config::STATS_Y + 2 * config::STATS_SPACING);
}

void Renderer::drawStat(const std::string& label, int value, float y) {
    drawText(label, LABEL_SIZE, {config::STATS_X, y});
    drawText(std::to_string(value), VALUE_SIZE, {config::STATS_X, y + config::STATS_VALUE_OFFSET});
}

void Renderer::drawBorder() {
    sf::RectangleShape border({config::COLS * config::CELL, config::ROWS * config::CELL});
    border.setPosition({config::BOARD_X, config::BOARD_Y});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(BORDER_THICKNESS);
    border.setOutlineColor(BORDER);
    window_.draw(border);
}

void Renderer::drawCell(sf::Vector2f position, int colorNumber) {
    const float side = config::CELL - 2 * CELL_GAP;
    sf::RectangleShape cell({side, side});
    cell.setPosition({position.x + CELL_GAP, position.y + CELL_GAP});
    cell.setFillColor(COLORS[colorNumber]);
    window_.draw(cell);
}

void Renderer::drawShape(const Piece& piece, sf::Vector2f origin, int firstRow) {
    for (int row = firstRow; row < config::SHAPE_SIZE; row++)
        for (int col = 0; col < config::SHAPE_SIZE; col++)
            if (piece.isFilled(row, col))
                drawCell(cellPosition(origin, row, col), piece.type);
}

void Renderer::drawText(const std::string& text, unsigned size, sf::Vector2f position) {
    sf::Text label(font_, text, size);
    label.setPosition(position);
    window_.draw(label);
}
