//
// Created by steve on 26/11/2024.
//

#include "Cell.h"

Cell::Cell(bool alive, bool obstacle) : alive(alive), obstacle(obstacle) {}

bool Cell::isAlive() const {
    return alive;
}

void Cell::setAlive(bool state) {
    alive = state;
}

bool Cell::IsObstacle() const {
    return obstacle;
}

void Cell::SetObstacle(bool state) {
    obstacle = state;
}
