#include <SFML/Graphics.hpp>
#include<iostream>
#include <optional>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <unordered_map>
using namespace std;
using namespace sf;
const int ROWS = 20;
const int COLS = 10;
const float CELL = 28.f;
const float BOARD_X = 260.f;
const float BOARD_Y = 20.f;

int board[ROWS][COLS] = {};

const string NAMES = "IOTSZJL";
const sf::Color COLORS[8] = {
    sf::Color(28, 30, 48),
    sf::Color(0, 220, 255),
    sf::Color(255, 220, 0),
    sf::Color(180, 80, 255),
    sf::Color(60, 220, 90),
    sf::Color(240, 60, 70),
    sf::Color(60, 110, 255),
    sf::Color(255, 150, 30)
};
unordered_map<string,vector<int>> shapes;

struct Piece{
    int type;
    vector<int> cells;
    int x, y;
};

Piece makePiece(int type) {
    return {type, shapes[string(1, NAMES[type - 1])], 3, -1};
}

bool collides(const Piece& p) {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            if (!p.cells[r * 4 + c]) continue;
            int br = p.y + r, bc = p.x + c;
            if (bc < 0 || bc >= COLS || br >= ROWS) return true;
            if (br >= 0 && board[br][bc]) return true;
        }
    return false;
}

void drawCell(sf::RenderWindow& window, float x, float y, sf::Color color) {
    sf::RectangleShape cell({CELL - 2.f, CELL - 2.f});
    cell.setPosition({x + 1.f, y + 1.f});
    cell.setFillColor(color);
    window.draw(cell);
}

void drawCurrent(sf::RenderWindow& window, const Piece& p) {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (p.cells[r * 4 + c] && p.y + r >= 0)
                drawCell(window, BOARD_X + (p.x + c) * CELL, BOARD_Y + (p.y + r) * CELL, COLORS[p.type]);
}

bool tryMove(Piece& p, int dx, int dy) {
    Piece moved = p;
    moved.x += dx;
    moved.y += dy;
    if (collides(moved)) return false;
    p = moved;
    return true;
}

void loadShapes(){
    ifstream file(ASSET_DIR "shapes.txt");
    if (!file) {
        cout << "Error opening shape.txt" << endl;
        return;
    }
    string name, row;
    while (file >> name) {
        vector<int> cells;
        for (int i = 0; i < 4 && file >> row; i++)
            for (char c : row) cells.push_back(c == '1');
        shapes[name] = cells;
    }
}
void menuScreen(){

}

void drawBoard(sf::RenderWindow& window) {
    sf::RectangleShape border({COLS * CELL, ROWS * CELL});
    border.setPosition({BOARD_X, BOARD_Y});
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(3.f);
    border.setOutlineColor(COLORS[1]);
    window.draw(border);

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            drawCell(window, BOARD_X + c * CELL, BOARD_Y + r * CELL, COLORS[board[r][c]]);
}

void gameScreen(sf::RenderWindow& window, const sf::Font& font, const Piece& next){
    drawBoard(window);

    sf::Text label(font, "NEXT", 18);
    label.setPosition({580.f, 40.f});
    window.draw(label);

    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++)
            if (next.cells[r * 4 + c])
                drawCell(window, 580.f + c * CELL, 70.f + r * CELL, COLORS[next.type]);
}

void openScreen() {
    loadShapes();
    if (shapes.size() != 7) return;

    sf::Font font;
    if (!font.openFromFile(ASSET_DIR "Orbitron-Bold.ttf")) {
        cout << "Error loading font" << endl;
        return;
    }

    srand(static_cast<unsigned>(time(nullptr)));
    Piece next = makePiece(rand() % 7 + 1);

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Tetris");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color(12, 12, 24));
        gameScreen(window, font, next);
        window.display();
    }
}

int main(){
    openScreen();
    return 0;
}