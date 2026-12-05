#include "Renderer.h"

#include <algorithm>
#include <array>
#include <cstdint>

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
const sf::Color HIGHLIGHT(0, 220, 255);
const sf::Color PANEL_FILL(20, 22, 38);
const sf::Color PANEL_BORDER(50, 56, 90);
constexpr std::uint8_t GHOST_ALPHA = 70;
constexpr float PANEL_BORDER_THICKNESS = 2.f;
constexpr float PANEL_WIDTH = 190.f;
constexpr float LEFT_PANEL_X = 35.f;
constexpr float RIGHT_PANEL_X = 555.f;
constexpr float STATS_PANEL_HEIGHT = 285.f;
constexpr float NEXT_PANEL_HEIGHT = 160.f;
constexpr float CONTINUE_OPTION_Y = 270.f;
constexpr float NEW_GAME_OPTION_Y = 325.f;
constexpr float BORDER_THICKNESS = 3.f;
constexpr float CELL_GAP = 1.f;
constexpr unsigned LABEL_SIZE = 18;
constexpr unsigned VALUE_SIZE = 28;
constexpr unsigned HEADING_SIZE = 30;
constexpr unsigned TITLE_SIZE = 72;

const sf::Color OVERLAY_SHADE(0, 0, 0, 210);
constexpr float OVERLAY_Y = 230.f;
constexpr float OVERLAY_HEIGHT = 130.f;
constexpr float WINDOW_CENTER_X = config::WINDOW_WIDTH / 2.f;
constexpr float BOARD_CENTER_X = config::BOARD_X + config::COLS * config::CELL / 2.f;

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
            drawCell(cellPosition(origin, row, col), COLORS[board.colorAt(row, col)]);
}

void Renderer::drawFallingPiece(const Piece& piece) {
    drawPieceOnBoard(piece, COLORS[piece.type]);
}

void Renderer::drawGhostPiece(const Piece& piece) {
    sf::Color faded = COLORS[piece.type];
    faded.a = GHOST_ALPHA;
    drawPieceOnBoard(piece, faded);
}

void Renderer::drawPieceOnBoard(const Piece& piece, sf::Color color) {
    const sf::Vector2f boardOrigin(config::BOARD_X, config::BOARD_Y);
    const sf::Vector2f pieceOrigin = cellPosition(boardOrigin, piece.y, piece.x);
    const int firstVisibleRow = std::max(0, -piece.y);
    drawShape(piece, pieceOrigin, firstVisibleRow, color);
}

void Renderer::drawNextPiece(const Piece& piece) {
    drawPanel({RIGHT_PANEL_X, config::BOARD_Y}, {PANEL_WIDTH, NEXT_PANEL_HEIGHT});
    drawText("NEXT", LABEL_SIZE, {config::NEXT_X, config::NEXT_LABEL_Y});
    drawShape(piece, {config::NEXT_X, config::NEXT_PIECE_Y}, 0, COLORS[piece.type]);
}

void Renderer::drawScore(const Score& score) {
    drawPanel({LEFT_PANEL_X, config::BOARD_Y}, {PANEL_WIDTH, STATS_PANEL_HEIGHT});
    drawStat("SCORE", score.points(), config::STATS_Y);
    drawStat("LEVEL", score.level(), config::STATS_Y + config::STATS_SPACING);
    drawStat("LINES", score.lines(), config::STATS_Y + 2 * config::STATS_SPACING);
}

void Renderer::drawStat(const std::string& label, int value, float y) {
    drawText(label, LABEL_SIZE, {config::STATS_X, y});
    drawText(std::to_string(value), VALUE_SIZE, {config::STATS_X, y + config::STATS_VALUE_OFFSET});
}

void Renderer::drawMenu(const Menu& menu) {
    drawCenteredText("TETRIS", TITLE_SIZE, WINDOW_CENTER_X, 120.f, HIGHLIGHT);

    if (menu.canContinue())
        drawMenuOption("CONTINUE", menu.selected() == MenuOption::Continue, CONTINUE_OPTION_Y);
    drawMenuOption("NEW GAME", menu.selected() == MenuOption::NewGame, NEW_GAME_OPTION_Y);

    drawCenteredText("UP / DOWN  choose     ENTER  select", LABEL_SIZE, WINDOW_CENTER_X, 420.f);
    drawCenteredText("ARROWS  move and rotate     SPACE  hard drop", LABEL_SIZE, WINDOW_CENTER_X, 455.f);
    drawCenteredText("P  pause     ESC  menu", LABEL_SIZE, WINDOW_CENTER_X, 490.f);
}

void Renderer::drawMenuOption(const std::string& text, bool isSelected, float y) {
    const std::string shownText = isSelected ? "> " + text + " <" : text;
    const sf::Color color = isSelected ? HIGHLIGHT : sf::Color::White;
    drawCenteredText(shownText, HEADING_SIZE, WINDOW_CENTER_X, y, color);
}

void Renderer::drawOverlay(const std::string& title, const std::string& hint) {
    sf::RectangleShape shade({config::COLS * config::CELL, OVERLAY_HEIGHT});
    shade.setPosition({config::BOARD_X, OVERLAY_Y});
    shade.setFillColor(OVERLAY_SHADE);
    window_.draw(shade);

    drawCenteredText(title, HEADING_SIZE, BOARD_CENTER_X, OVERLAY_Y + 25.f);
    drawCenteredText(hint, LABEL_SIZE, BOARD_CENTER_X, OVERLAY_Y + 80.f);
}

void Renderer::drawCenteredText(const std::string& text, unsigned size, float centerX, float y,
                                sf::Color color) {
    sf::Text label(font_, text, size);
    label.setFillColor(color);
    const float width = label.getLocalBounds().size.x;
    label.setPosition({centerX - width / 2.f, y});
    window_.draw(label);
}

void Renderer::drawBorder() {
    sf::RectangleShape border({config::COLS * config::CELL, config::ROWS * config::CELL});
    border.setPosition({config::BOARD_X, config::BOARD_Y});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(BORDER_THICKNESS);
    border.setOutlineColor(BORDER);
    window_.draw(border);
}

void Renderer::drawPanel(sf::Vector2f position, sf::Vector2f size) {
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor(PANEL_FILL);
    panel.setOutlineThickness(PANEL_BORDER_THICKNESS);
    panel.setOutlineColor(PANEL_BORDER);
    window_.draw(panel);
}

void Renderer::drawCell(sf::Vector2f position, sf::Color color) {
    const float side = config::CELL - 2 * CELL_GAP;
    sf::RectangleShape cell({side, side});
    cell.setPosition({position.x + CELL_GAP, position.y + CELL_GAP});
    cell.setFillColor(color);
    window_.draw(cell);
}

void Renderer::drawShape(const Piece& piece, sf::Vector2f origin, int firstRow, sf::Color color) {
    for (int row = firstRow; row < config::SHAPE_SIZE; row++)
        for (int col = 0; col < config::SHAPE_SIZE; col++)
            if (piece.isFilled(row, col))
                drawCell(cellPosition(origin, row, col), color);
}

void Renderer::drawText(const std::string& text, unsigned size, sf::Vector2f position) {
    sf::Text label(font_, text, size);
    label.setPosition(position);
    window_.draw(label);
}
