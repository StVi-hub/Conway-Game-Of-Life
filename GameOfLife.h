//
// Created by steve on 28/11/2024.
//

// GameOfLife.h
#ifndef GAMEOFLIFE_H
#define GAMEOFLIFE_H

#include "Grid.h"
#include "SaveFile.h"
#include <SFML/Graphics.hpp>
#include <unordered_set>

class GameOfLife {
public:
    GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML, bool isToric);
    void run();
    void runSFML();
    void runConsole();
    void setSpeed(int newSpeed);
    int getSpeed() const;
    void togglePause();
    bool isPaused() const;
    void update();
    void draw(sf::RenderWindow& window) const;
    int getcurrentIteration() const;
    int getAliveCellCount() const;
    int getDeadCellCount() const;
    const Grid& getGrid() const;
    int getCellSize() const;
    sf::Color getCellColor(int x, int y) const;
    void createFigure(std::string filename);
    void setXCursor(int x);
    void setYCursor(int y);
    int getXCursor() const;
    int getYCursor() const;
    sf::RectangleShape createCursor() const;
private:
    bool afficherCursor;
    int xCursor=0;
    int yCursor=0;
    Grid grid;
    int maxIterations;
    int speed;
    int useSFML;
    bool paused;
    int currentIteration=0;
    int cellSize = 10;
    std::string previousState;
};

#endif // GAMEOFLIFE_H