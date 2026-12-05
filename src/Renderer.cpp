#include "Renderer.h"

#include <algorithm>
#include <cstdint>

namespace {

constexpr float CELL_GAP = 1.f;
constexpr float BLOCK_SIDE = config::CELL - 2 * CELL_GAP;
constexpr float BEVEL_HEIGHT = 4.f;
constexpr float OUTLINE_BLOCK_THICKNESS = 3.f;
constexpr float SHADE_AMOUNT = 0.4f;
constexpr std::uint8_t GHOST_ALPHA = 70;

constexpr float BORDER_THICKNESS = 3.f;
constexpr float PANEL_BORDER_THICKNESS = 2.f;
constexpr float PANEL_WIDTH = 190.f;
constexpr float LEFT_PANEL_X = 35.f;
constexpr float RIGHT_PANEL_X = 555.f;
constexpr float STATS_PANEL_HEIGHT = 285.f;
constexpr float PREVIEW_PANEL_HEIGHT = 160.f;
constexpr float NEXT_PANEL_Y = config::BOARD_Y;
constexpr float HOLD_PANEL_Y = 200.f;
constexpr float PREVIEW_X = 580.f;
constexpr float PREVIEW_LABEL_OFFSET = 20.f;
constexpr float PREVIEW_PIECE_OFFSET = 50.f;
constexpr float STATS_X = 60.f;
constexpr float STATS_Y = 40.f;
constexpr float STATS_SPACING = 90.f;
constexpr float STATS_VALUE_OFFSET = 28.f;

constexpr unsigned HINT_SIZE = 14;
constexpr unsigned LABEL_SIZE = 18;
constexpr unsigned ITEM_SIZE = 22;
constexpr unsigned VALUE_SIZE = 28;
constexpr unsigned HEADING_SIZE = 30;
constexpr unsigned TITLE_SIZE = 56;
constexpr float TITLE_Y = 35.f;
constexpr float HINT_Y = 570.f;
constexpr float SAMPLES_Y = 530.f;

const sf::Color OVERLAY_SHADE(0, 0, 0, 210);
constexpr float OVERLAY_Y = 230.f;
constexpr float OVERLAY_HEIGHT = 130.f;
constexpr float WINDOW_CENTER_X = config::WINDOW_WIDTH / 2.f;
constexpr float BOARD_CENTER_X = config::BOARD_X + config::COLS * config::CELL / 2.f;

sf::Vector2f cellPosition(sf::Vector2f origin, int row, int col) {
    return {origin.x + col * config::CELL, origin.y + row * config::CELL};
}

sf::Color blend(sf::Color from, sf::Color to, float amount) {
    const auto channel = [amount](std::uint8_t a, std::uint8_t b) {
        return static_cast<std::uint8_t>(a + (b - a) * amount);
    };
    return {channel(from.r, to.r), channel(from.g, to.g), channel(from.b, to.b)};
}

sf::Color withAlpha(sf::Color color, std::uint8_t alpha) {
    color.a = alpha;
    return color;
}

}

Renderer::Renderer(sf::RenderWindow& window, const sf::Font& font, const Theme& theme, BlockStyle style)
    : window_(window), font_(font), theme_(theme), style_(style) {}

void Renderer::clear() {
    window_.clear(theme_.background);
}

void Renderer::drawBoard(const Board& board) {
    drawBorder();

    const sf::Vector2f origin(config::BOARD_X, config::BOARD_Y);
    for (int row = 0; row < config::ROWS; row++) {
        for (int col = 0; col < config::COLS; col++) {
            const int type = board.colorAt(row, col);
            if (type == 0)
                drawEmptyOrGhostCell(cellPosition(origin, row, col), theme_.emptyCell);
            else
                drawBlock(cellPosition(origin, row, col), theme_.pieceColor(type));
        }
    }
}

void Renderer::drawFallingPiece(const Piece& piece) {
    drawShapeOnBoard(piece, theme_.pieceColor(piece.type), true);
}

void Renderer::drawGhostPiece(const Piece& piece) {
    drawShapeOnBoard(piece, withAlpha(theme_.pieceColor(piece.type), GHOST_ALPHA), false);
}

void Renderer::drawNextPiece(const Piece& piece) {
    drawPreview("NEXT", piece, NEXT_PANEL_Y);
}

void Renderer::drawHeldPiece(const std::optional<Piece>& piece, const std::string& keyLabel) {
    drawPreview("HOLD  " + keyLabel, piece, HOLD_PANEL_Y);
}

void Renderer::drawScore(const Score& score) {
    drawPanel({LEFT_PANEL_X, config::BOARD_Y}, {PANEL_WIDTH, STATS_PANEL_HEIGHT});
    drawStat("SCORE", score.points(), STATS_Y);
    drawStat("LEVEL", score.level(), STATS_Y + STATS_SPACING);
    drawStat("LINES", score.lines(), STATS_Y + 2 * STATS_SPACING);
}

void Renderer::drawMenu(const Menu& menu, const std::string& hint) {
    drawCenteredText(menu.title(), TITLE_SIZE, WINDOW_CENTER_X, TITLE_Y, theme_.accent);

    for (std::size_t i = 0; i < menu.items().size(); i++) {
        const bool isSelected = i == menu.selectedIndex();
        const std::string& label = menu.items()[i].label;
        drawCenteredText(isSelected ? "> " + label + " <" : label, ITEM_SIZE, WINDOW_CENTER_X,
                         menu.rowY(i), isSelected ? theme_.accent : theme_.text);
    }

    drawCenteredText(hint, HINT_SIZE, WINDOW_CENTER_X, HINT_Y, theme_.text);
}

void Renderer::drawBlockSamples() {
    const float left = WINDOW_CENTER_X - config::PIECE_TYPES * config::CELL / 2.f;
    for (int type = 1; type <= config::PIECE_TYPES; type++)
        drawBlock({left + (type - 1) * config::CELL, SAMPLES_Y}, theme_.pieceColor(type));
}

void Renderer::drawOverlay(const std::string& title, const std::string& hint) {
    drawRectangle({config::BOARD_X, OVERLAY_Y}, {config::COLS * config::CELL, OVERLAY_HEIGHT}, OVERLAY_SHADE);
    drawCenteredText(title, HEADING_SIZE, BOARD_CENTER_X, OVERLAY_Y + 25.f, sf::Color::White);
    drawCenteredText(hint, HINT_SIZE, BOARD_CENTER_X, OVERLAY_Y + 85.f, sf::Color::White);
}

void Renderer::drawRectangle(sf::Vector2f position, sf::Vector2f size, sf::Color color) {
    sf::RectangleShape rectangle(size);
    rectangle.setPosition(position);
    rectangle.setFillColor(color);
    window_.draw(rectangle);
}

void Renderer::drawBorder() {
    sf::RectangleShape border({config::COLS * config::CELL, config::ROWS * config::CELL});
    border.setPosition({config::BOARD_X, config::BOARD_Y});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(BORDER_THICKNESS);
    border.setOutlineColor(theme_.accent);
    window_.draw(border);
}

void Renderer::drawPanel(sf::Vector2f position, sf::Vector2f size) {
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor(theme_.panel);
    panel.setOutlineThickness(PANEL_BORDER_THICKNESS);
    panel.setOutlineColor(theme_.panelBorder);
    window_.draw(panel);
}

void Renderer::drawEmptyOrGhostCell(sf::Vector2f position, sf::Color color) {
    drawRectangle({position.x + CELL_GAP, position.y + CELL_GAP}, {BLOCK_SIDE, BLOCK_SIDE}, color);
}

void Renderer::drawBlock(sf::Vector2f position, sf::Color color) {
    const sf::Vector2f corner(position.x + CELL_GAP, position.y + CELL_GAP);

    if (style_ == BlockStyle::Outline) {
        sf::RectangleShape block({BLOCK_SIDE, BLOCK_SIDE});
        block.setPosition(corner);
        block.setFillColor(withAlpha(color, GHOST_ALPHA));
        block.setOutlineThickness(-OUTLINE_BLOCK_THICKNESS);
        block.setOutlineColor(color);
        window_.draw(block);
        return;
    }

    drawRectangle(corner, {BLOCK_SIDE, BLOCK_SIDE}, color);
    if (style_ == BlockStyle::Bevel) {
        drawRectangle(corner, {BLOCK_SIDE, BEVEL_HEIGHT}, blend(color, sf::Color::White, SHADE_AMOUNT));
        drawRectangle({corner.x, corner.y + BLOCK_SIDE - BEVEL_HEIGHT}, {BLOCK_SIDE, BEVEL_HEIGHT},
                      blend(color, sf::Color::Black, SHADE_AMOUNT));
    }
}

void Renderer::drawShapeOnBoard(const Piece& piece, sf::Color color, bool isSolid) {
    const sf::Vector2f boardOrigin(config::BOARD_X, config::BOARD_Y);
    const sf::Vector2f pieceOrigin = cellPosition(boardOrigin, piece.y, piece.x);
    const int firstVisibleRow = std::max(0, -piece.y);
    drawShape(piece, pieceOrigin, firstVisibleRow, color, isSolid);
}

void Renderer::drawShape(const Piece& piece, sf::Vector2f origin, int firstRow, sf::Color color,
                         bool isSolid) {
    for (int row = firstRow; row < config::SHAPE_SIZE; row++) {
        for (int col = 0; col < config::SHAPE_SIZE; col++) {
            if (!piece.isFilled(row, col)) continue;
            if (isSolid)
                drawBlock(cellPosition(origin, row, col), color);
            else
                drawEmptyOrGhostCell(cellPosition(origin, row, col), color);
        }
    }
}

void Renderer::drawPreview(const std::string& label, const std::optional<Piece>& piece, float panelY) {
    drawPanel({RIGHT_PANEL_X, panelY}, {PANEL_WIDTH, PREVIEW_PANEL_HEIGHT});
    drawText(label, LABEL_SIZE, {PREVIEW_X, panelY + PREVIEW_LABEL_OFFSET}, theme_.text);
    if (piece)
        drawShape(*piece, {PREVIEW_X, panelY + PREVIEW_PIECE_OFFSET}, 0, theme_.pieceColor(piece->type), true);
}

void Renderer::drawStat(const std::string& label, int value, float y) {
    drawText(label, LABEL_SIZE, {STATS_X, y}, theme_.text);
    drawText(std::to_string(value), VALUE_SIZE, {STATS_X, y + STATS_VALUE_OFFSET}, theme_.text);
}

void Renderer::drawText(const std::string& text, unsigned size, sf::Vector2f position, sf::Color color) {
    sf::Text label(font_, text, size);
    label.setPosition(position);
    label.setFillColor(color);
    window_.draw(label);
}

void Renderer::drawCenteredText(const std::string& text, unsigned size, float centerX, float y,
                                sf::Color color) {
    sf::Text label(font_, text, size);
    const float width = label.getLocalBounds().size.x;
    drawText(text, size, {centerX - width / 2.f, y}, color);
}
