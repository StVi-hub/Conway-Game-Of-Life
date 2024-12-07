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
    GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML);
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
    int getXCursor();
    int getYCursor();
    sf::RectangleShape createCursor();
private:
    bool afficherCursor;
    int xCursor;
    int yCursor;
    Grid grid;
    int maxIterations;
    int speed;
    int useSFML;
    bool paused;
    int currentIteration=0;
    const int cellSize = 10;
    std::unordered_set<std::string> previousStates;
};

#endif // GAMEOFLIFE_H