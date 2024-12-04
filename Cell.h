//
// Created by steve on 26/11/2024.
//

#ifndef CELL_H
#define CELL_H

class Cell {
private:
    bool alive;
    bool obstacle;
public:
    Cell(bool alive = false, bool obstacle = false);

    bool isAlive() const;
    void setAlive(bool state);

    bool IsObstacle() const;
    void SetObstacle(bool state);
};

#endif // CELL_H