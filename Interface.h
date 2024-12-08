//
// Created by steve on 28/11/2024.
//

// Interface.h
// Interface.h
#ifndef INTERFACE_H
#define INTERFACE_H

#include <SFML/Graphics.hpp>
#include <tuple>

class GameOfLife;

class Interface {
public:
    static void Interaction();
    void compteur(GameOfLife& game) const;
    void handleButtonPress(sf::RenderWindow& window, GameOfLife& game) const;
    static std::tuple<std::string, int, int, int, bool> getUserInput();
    void handleEvents(sf::RenderWindow& window, GameOfLife& game) const;
    void handleKeyPress(GameOfLife& game) const;
    void runSFML(GameOfLife& game);
    void setXCursor(int x);
    int getXCursor() const { return xCursor; }
    int getYCursor() const { return yCursor; }
    void setYCursor(int y);
    int getCellSize() const;
    void setCellSize(int size);
private:
    void createButtons() const;
    void drawButtons(sf::RenderWindow& window) const;
    void drawText(sf::RenderWindow& window, const GameOfLife& game, const sf::Font& font) const;
    void draw(sf::RenderWindow& window, const GameOfLife& game) const;
    sf::Color getCellColor(const GameOfLife& game, int x, int y) const;
    sf::RectangleShape createCursor(const GameOfLife& game) const;

    mutable sf::CircleShape slowButton;
    mutable sf::CircleShape speedButton;
    mutable sf::CircleShape pauseButton;
    int xCursor = 0;
    int yCursor = 0;
    int cellSize = 10;
};

#endif // INTERFACE_H
