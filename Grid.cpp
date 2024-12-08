// Grid.cpp
#include "Grid.h"
#include <iostream>
#include <future>
#include <sstream>

//*Problem of nesting solved for update section
//**Problem nesting in grid to string
//** Have to add the option to set the grid toric or not

using namespace std;

Grid::Grid(int width, int height, bool isToric) : width(width), height(height), isToric(isToric), cells(width, vector<Cell>(height)) {}

void Grid::update() {
    // Crée une copie de l'état actuel des cellules pour stocker les nouveaux états
    std::vector<std::vector<Cell>> nextCells = cells;

    // Nombre de threads à utiliser
    int numThreads = std::thread::hardware_concurrency();
    int rowsPerThread = height / numThreads;

    std::vector<std::thread> threads;

    // Lancer les threads
    for (int t = 0; t < numThreads; ++t) {
        int startRow = t * rowsPerThread;
        int endRow = (t == numThreads - 1) ? height : startRow + rowsPerThread;

        // Appel de la méthode updateSection dans un thread
        threads.emplace_back(&Grid::updateSection, this, startRow, endRow, std::ref(nextCells));
    }

    // Attendre que tous les threads terminent
    for (std::thread& th : threads) {
        if (th.joinable()) {
            th.join();
        }
    }

    // Mettre à jour la grille principale avec les nouveaux états
    cells = nextCells;
}

std::string Grid::gridToString() const {
    std::string result;
    for (int y = 0; y < getHeight(); ++y) {
        for (int x = 0; x < getWidth(); ++x) {
            result += isCellObstacle(x, y) ?  (isCellAlive(x,y) ? 'X' : 'x') : (isCellAlive(x, y) ? '1' : '0'); //**To look further, because nesting could make some problems
            result += ' '; // Add a space between each cell
        }
        result += '\n'; // Add a newline at the end of each row
    }
    return result;

}

void Grid::updateSection(int startRow, int endRow, std::vector<std::vector<Cell>>& nextCells) {
    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            if (isCellObstacle(x, y)) {
                continue; // Ignore obstacles
            }

            int aliveNeighbors = countAliveNeighbors(x, y);
            bool isAlive = isCellAlive(x, y);

            // Apply the rules of the game of life
            if (isAlive && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                nextCells[x][y].setAlive(false); // Dies by loneliness or overpopulation
            } else if (!isAlive && aliveNeighbors == 3) {
                nextCells[x][y].setAlive(true); // Comes to life by reproduction
            }
        }
    }
}

void Grid::display() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (cells[x][y].IsObstacle()) {
                cout << (cells[x][y].isAlive() ? 'X' : 'x');
            } else {
                cout << (cells[x][y].isAlive() ? '1' : '0');
            }
            cout << ' ';
        }
        cout << '\n';
    }
    cout << "-----------------------------------------------------------------------------------------" << '\n';
}

void Grid::setCellState(int x, int y, bool state) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].setAlive(state);
    }
}

void Grid::setCellObstacle(int x, int y, bool state) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].SetObstacle(state);
    }
}

bool Grid::isCellAlive(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].isAlive();
    }
    return false;
}

bool Grid::isCellObstacle(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].IsObstacle();
    }
    return false;
}

int Grid::countAliveNeighbors(int x, int y) const {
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

// Grid.cpp
int Grid::countAliveCells() const {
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
    // Check if the figure is larger than the grid
    if (this->height < figure.getHeight() || this->width < figure.getWidth()) {
        std::cerr << "The figure is too large for the grid" << std::endl;
        return;
    }

    // Iterate over all cells in the figure
    for (int i = 0; i < figure.getHeight(); ++i) {
        for (int j = 0; j < figure.getWidth(); ++j) {
            // Calculate the position in the main grid
            int a = (i + y) % this->height;
            int b = (j + x) % this->width;

            // Handle negative indices
            if (a < 0) a += this->height;
            if (b < 0) b += this->width;

            // Check if the current cell in the main grid is not an obstacle
            if (!this->isCellObstacle(b, a)) {
                // Set the state of the cells in the main grid
                bool cellAlive = figure.isCellAlive(j, i);
                bool cellObstacle = figure.isCellObstacle(j, i);

                this->setCellState(b, a, cellAlive);
                this->setCellObstacle(b, a, cellObstacle);
            }
        }
    }
}
