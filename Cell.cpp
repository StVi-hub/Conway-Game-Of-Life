//
// Created by steve on 26/11/2024.
//

#include "Cell.h"

// Constructor for the Cell class, initializes the cell's alive and obstacle states
Cell::Cell(bool alive, bool obstacle) : alive(alive), obstacle(obstacle) {}

// Returns whether the cell is alive
bool Cell::isAlive() const {
    return alive;
}

// Sets the alive state of the cell
void Cell::setAlive(bool state) {
    alive = state;
}

// Returns whether the cell is an obstacle
bool Cell::IsObstacle() const {
    return obstacle;
}

// Sets the obstacle state of the cell
void Cell::SetObstacle(bool state) {
    obstacle = state;
}