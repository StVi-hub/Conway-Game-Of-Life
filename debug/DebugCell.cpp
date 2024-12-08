//
// Created by steve on 26/11/2024.
//

#include "DebugCell.h"
#include <iostream>

Cell::Cell(bool alive, bool obstacle) : alive(alive), obstacle(obstacle) {
    std::cout << "Cell constructor called with alive: " << alive << ", obstacle: " << obstacle << std::endl;
}

bool Cell::isAlive() const {
    std::cout << "Cell::isAlive called" << std::endl;
    return alive;
}

void Cell::setAlive(bool state) {
    std::cout << "Cell::setAlive called with state: " << state << std::endl;
    alive = state;
}

bool Cell::IsObstacle() const {
    std::cout << "Cell::IsObstacle called" << std::endl;
    return obstacle;
}

void Cell::SetObstacle(bool state) {
    std::cout << "Cell::SetObstacle called with state: " << state << std::endl;
    obstacle = state;
}