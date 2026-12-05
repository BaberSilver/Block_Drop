#pragma once

#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

#include "Board.h"
#include "Menu.h"
#include "Piece.h"
#include "Score.h"
#include "Theme.h"

class Renderer {
public:
    Renderer(sf::RenderWindow& window, const sf::Font& font, const Theme& theme, BlockStyle style);

    void clear();
    void drawBoard(const Board& board);
    void drawFallingPiece(const Piece& piece);
    void drawGhostPiece(const Piece& piece);
    void drawNextPiece(const Piece& piece);
    void drawHeldPiece(const std::optional<Piece>& piece, const std::string& keyLabel);
    void drawScore(const Score& score);
    void drawMenu(const Menu& menu, const std::string& hint);
    void drawBlockSamples();
    void drawOverlay(const std::string& title, const std::string& hint);

private:
    sf::RenderWindow& window_;
    const sf::Font& font_;
    const Theme& theme_;
    BlockStyle style_;

    void drawRectangle(sf::Vector2f position, sf::Vector2f size, sf::Color color);
    void drawBorder();
    void drawPanel(sf::Vector2f position, sf::Vector2f size);
    void drawEmptyOrGhostCell(sf::Vector2f position, sf::Color color);
    void drawBlock(sf::Vector2f position, sf::Color color);
    void drawShapeOnBoard(const Piece& piece, sf::Color color, bool isSolid);
    void drawShape(const Piece& piece, sf::Vector2f origin, int firstRow, sf::Color color, bool isSolid);
    void drawPreview(const std::string& label, const std::optional<Piece>& piece, float panelY);
    void drawStat(const std::string& label, int value, float y);
    void drawText(const std::string& text, unsigned size, sf::Vector2f position, sf::Color color);
    void drawCenteredText(const std::string& text, unsigned size, float centerX, float y, sf::Color color);
};
