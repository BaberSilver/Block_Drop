#pragma once

#include <string>

#include <SFML/Graphics.hpp>

#include "Board.h"
#include "Menu.h"
#include "Piece.h"
#include "Score.h"

class Renderer {
public:
    Renderer(sf::RenderWindow& window, const sf::Font& font);

    void clear();
    void drawBoard(const Board& board);
    void drawFallingPiece(const Piece& piece);
    void drawGhostPiece(const Piece& piece);
    void drawNextPiece(const Piece& piece);
    void drawScore(const Score& score);
    void drawMenu(const Menu& menu);
    void drawOverlay(const std::string& title, const std::string& hint);

private:
    sf::RenderWindow& window_;
    const sf::Font& font_;

    void drawBorder();
    void drawPanel(sf::Vector2f position, sf::Vector2f size);
    void drawCell(sf::Vector2f position, sf::Color color);
    void drawShape(const Piece& piece, sf::Vector2f origin, int firstRow, sf::Color color);
    void drawPieceOnBoard(const Piece& piece, sf::Color color);
    void drawStat(const std::string& label, int value, float y);
    void drawMenuOption(const std::string& text, bool isSelected, float y);
    void drawText(const std::string& text, unsigned size, sf::Vector2f position);
    void drawCenteredText(const std::string& text, unsigned size, float centerX, float y,
                          sf::Color color = sf::Color::White);
};
