//
// Created by steve on 26/11/2024.
//

// Grid.h
#ifndef GRID_H
#define GRID_H

#include <vector>
#include "Cell.h"
#include <string>

class Grid {
private:
    int countAliveNeighbors(int x, int y) const;
    int countAliveNeighborsTo(int x, int y) const;
    int width, height;
    std::vector<std::vector<Cell>> cells;
    void updateSection(int startRow, int endRow, std::vector<std::vector<Cell>>& newCells);
public:
    bool isToric;
    Grid(int width, int height, bool isToric);
    void update();
    void display() const;
    void setCellState(int x, int y, bool state);
    void setCellObstacle(int x, int y, bool state);
    bool isCellAlive(int x, int y) const;
    bool isCellObstacle(int x, int y) const;
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int countAliveCells() const;
    int countDeadCells() const;
    std::string gridToString() const;
    void fusionGrid(Grid &figure, int x, int y);
};

#endif // GRID_H