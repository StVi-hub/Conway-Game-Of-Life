//
// Created by steve on 28/11/2024.
//

// GameOfLife.h
// GameOfLife.h
#ifndef GAMEOFLIFE_H
#define GAMEOFLIFE_H

#include "Grid.h"
#include "SaveFile.h"
#include "Interface.h"

class GameOfLife {
public:
    GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML, bool isToric);
    GameOfLife(const Grid& grid, int maxIterations, int speed, int useSFML, bool isToric);
    void run();
    void runSFML();
    void runConsole();
    void setSpeed(int newSpeed);
    int getSpeed() const;
    void togglePause();
    bool isPaused() const;
    void update();
    int getcurrentIteration() const;
    int getAliveCellCount() const;
    int getDeadCellCount() const;
    const Grid& getGrid() const;
    void createFigure(const std::string& filename, const Interface& interface);private:
    Grid grid;
    int maxIterations;
    int speed;
    int useSFML;
    bool paused;
    int currentIteration;
    std::string previousState;
};

#endif // GAMEOFLIFE_H