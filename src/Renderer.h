#pragma once

#include <string>

#include <SFML/Graphics.hpp>

#include "Board.h"
#include "Piece.h"
#include "Score.h"

class Renderer {
public:
    Renderer(sf::RenderWindow& window, const sf::Font& font);

    void clear();
    void drawBoard(const Board& board);
    void drawFallingPiece(const Piece& piece);
    void drawNextPiece(const Piece& piece);
    void drawScore(const Score& score);
    void drawMenu();
    void drawOverlay(const std::string& title, const std::string& hint);

private:
    sf::RenderWindow& window_;
    const sf::Font& font_;

    void drawBorder();
    void drawCell(sf::Vector2f position, int colorNumber);
    void drawShape(const Piece& piece, sf::Vector2f origin, int firstRow);
    void drawText(const std::string& text, unsigned size, sf::Vector2f position);
    void drawStat(const std::string& label, int value, float y);
    void drawCenteredText(const std::string& text, unsigned size,float centerX, float y);    
};
