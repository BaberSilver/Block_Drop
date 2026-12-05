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

const unordered_map<string_view,vector<int>> shape;

void loadShapes(){
    fstream file("shapes.txt");
    if(!file.is_open()){
        cout<<"Error opening file"<<endl;
        return; 
    }
}

void openScreen() {
    loadShapes();
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Tetris");
    while (window.isOpen()) {

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.display();
    }
}

int main(){
    openScreen();
    return 0;
}