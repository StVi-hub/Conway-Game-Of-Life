//
// Created by steve on 28/11/2024.
//

// Interface.h
#ifndef INTERFACE_H
#define INTERFACE_H

#include <SFML/Graphics.hpp>
#include "GameOfLife.h"

class Interface {
public:
    static void Interaction();
    void compteur(GameOfLife& game) const;
    void handleButtonPress(sf::RenderWindow& window, GameOfLife& game) const;
    static std::tuple<std::string, int, int, int, bool> getUserInput() ;
    void handleEvents(sf::RenderWindow& window, GameOfLife& game) const;
    void handleKeyPress(GameOfLife& game) const;
private:
    void createButtons() const;
    void drawButtons(sf::RenderWindow& window) const;
    void drawText(sf::RenderWindow& window, const GameOfLife& game, const sf::Font& font) const;

    mutable sf::CircleShape slowButton;
    mutable sf::CircleShape speedButton;
    mutable sf::CircleShape pauseButton;
};

#endif // INTERFACE_H
