#pragma once

#include <array>

#include <SFML/Graphics/Color.hpp>

#include "Config.h"

struct Theme {
    const char* name;
    sf::Color background;
    sf::Color emptyCell;
    sf::Color panel;
    sf::Color panelBorder;
    sf::Color accent;
    sf::Color text;
    std::array<sf::Color, config::PIECE_TYPES> pieces;

    sf::Color pieceColor(int type) const { return pieces[type - 1]; }
};

enum class BlockStyle { Flat, Bevel, Outline, Count };

constexpr const char* BLOCK_STYLE_NAMES[] = {"FLAT", "BEVEL", "OUTLINE"};

inline const std::array<Theme, 3> THEMES = {{
    {"NEON", {12, 12, 24}, {28, 30, 48}, {20, 22, 38}, {50, 56, 90}, {0, 220, 255}, {255, 255, 255},
     {{{0, 220, 255}, {255, 220, 0}, {180, 80, 255}, {60, 220, 90}, {240, 60, 70}, {60, 110, 255},
       {255, 150, 30}}}},
    {"PASTEL", {46, 42, 62}, {62, 57, 82}, {56, 51, 76}, {120, 110, 150}, {255, 175, 204},
     {250, 245, 255},
     {{{162, 210, 255}, {255, 236, 160}, {205, 180, 219}, {183, 228, 199}, {255, 173, 173},
       {160, 180, 255}, {255, 201, 150}}}},
    {"RETRO", {15, 32, 15}, {27, 52, 27}, {22, 44, 22}, {80, 120, 60}, {198, 222, 100},
     {220, 235, 170},
     {{{155, 188, 15}, {198, 222, 100}, {120, 160, 40}, {175, 205, 70}, {100, 140, 50},
       {139, 172, 15}, {215, 232, 140}}}},
}};
