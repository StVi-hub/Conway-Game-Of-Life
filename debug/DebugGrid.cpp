#include "DebugGrid.h"
#include <iostream>
#include <future>
#include <sstream>

Grid::Grid(int width, int height, bool isToric) : width(width), height(height), isToric(isToric), cells(width, std::vector<Cell>(height)) {
    std::cout << "Grid constructor called with width: " << width << ", height: " << height << ", isToric: " << isToric << std::endl;
}

void Grid::update() {
    std::cout << "Grid::update called" << std::endl;
    std::vector<std::vector<Cell>> nextCells = cells;
    int numThreads = std::thread::hardware_concurrency();
    int rowsPerThread = height / numThreads;
    std::vector<std::thread> threads;

    for (int t = 0; t < numThreads; ++t) {
        int startRow = t * rowsPerThread;
        int endRow = (t == numThreads - 1) ? height : startRow + rowsPerThread;
        threads.emplace_back(&Grid::updateSection, this, startRow, endRow, std::ref(nextCells));
    }

    for (std::thread& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    cells = nextCells;
}

std::string Grid::gridToString() const {
    std::cout << "Grid::gridToString called" << std::endl;
    std::string result;
    for (int y = 0; y < getHeight(); ++y) {
        for (int x = 0; x < getWidth(); ++x) {
            result += isCellObstacle(x, y) ?  (isCellAlive(x,y) ? 'X' : 'x') : (isCellAlive(x, y) ? '1' : '0');
            result += ' ';
        }
        result += '\n';
    }
    return result;
}

void Grid::updateSection(int startRow, int endRow, std::vector<std::vector<Cell>>& nextCells) {
    std::cout << "Grid::updateSection called with startRow: " << startRow << ", endRow: " << endRow << std::endl;
    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            if (isCellObstacle(x, y)) {
                continue;
            }

            int aliveNeighbors = countAliveNeighbors(x, y);
            bool isAlive = isCellAlive(x, y);

            if (isAlive && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                nextCells[x][y].setAlive(false);
            } else if (!isAlive && aliveNeighbors == 3) {
                nextCells[x][y].setAlive(true);
            }
        }
    }
}

void Grid::display() const {
    std::cout << "Grid::display called" << std::endl;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (cells[x][y].IsObstacle()) {
                std::cout << (cells[x][y].isAlive() ? 'X' : 'x');
            } else {
                std::cout << (cells[x][y].isAlive() ? '1' : '0');
            }
            std::cout << ' ';
        }
        std::cout << '\n';
    }
    std::cout << "-----------------------------------------------------------------------------------------" << '\n';
}

void Grid::setCellState(int x, int y, bool state) {
    std::cout << "Grid::setCellState called with x: " << x << ", y: " << y << ", state: " << state << std::endl;
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].setAlive(state);
    }
}

void Grid::setCellObstacle(int x, int y, bool state) {
    std::cout << "Grid::setCellObstacle called with x: " << x << ", y: " << y << ", state: " << state << std::endl;
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].SetObstacle(state);
    }
}

bool Grid::isCellAlive(int x, int y) const {
    std::cout << "Grid::isCellAlive called with x: " << x << ", y: " << y << std::endl;
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].isAlive();
    }
    return false;
}

bool Grid::isCellObstacle(int x, int y) const {
    std::cout << "Grid::isCellObstacle called with x: " << x << ", y: " << y << std::endl;
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].IsObstacle();
    }
    return false;
}

int Grid::countAliveNeighbors(int x, int y) const {
    std::cout << "Grid::countAliveNeighbors called with x: " << x << ", y: " << y << std::endl;
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            int nx = x + i;
            int ny = y + j;
            if (isToric) {
                nx = (nx + width) % width;
                ny = (ny + height) % height;
            }
            if (nx >= 0 && nx < width && ny >= 0 && ny < height && isCellAlive(nx, ny)) {
                count++;
            }
        }
    }
    return count;
}

int Grid::countAliveCells() const {
    std::cout << "Grid::countAliveCells called" << std::endl;
    int count = 0;
    for (int x = 0; x < getWidth(); ++x) {
        for (int y = 0; y < getHeight(); ++y) {
            if (isCellAlive(x, y)) {
                count++;
            }
        }
    }
    return count;
}

int Grid::countDeadCells() const {
    std::cout << "Grid::countDeadCells called" << std::endl;
    int count = 0;
    for (int x = 0; x < getWidth(); ++x) {
        for (int y = 0; y < getHeight(); ++y) {
            if (!isCellAlive(x, y)) {
                count++;
            }
        }
    }
    return count;
}

void Grid::fusionGrid(Grid &figure, int y, int x) {
    std::cout << "Grid::fusionGrid called with y: " << y << ", x: " << x << std::endl;
    if (this->height < figure.getHeight() || this->width < figure.getWidth()) {
        std::cerr << "The figure is too large for the grid" << std::endl;
        return;
    }

    for (int i = 0; i < figure.getHeight(); ++i) {
        for (int j = 0; j < figure.getWidth(); ++j) {
            int a = (i + y) % this->height;
            int b = (j + x) % this->width;

            if (a < 0) a += this->height;
            if (b < 0) b += this->width;

            if (!this->isCellObstacle(b, a)) {
                bool cellAlive = figure.isCellAlive(j, i);
                bool cellObstacle = figure.isCellObstacle(j, i);

                this->setCellState(b, a, cellAlive);
                this->setCellObstacle(b, a, cellObstacle);
            }
        }
    }
}