// Grid.cpp
#include "Grid.h"
#include <iostream>
#include <future>
#include <sstream>

//*Problem of nesting solved for update section
//**Problem nesting in grid to string
//** Have to add the option to set the grid toric or not

using namespace std;


// Constructor for the Grid class

Grid::Grid(int width, int height, bool isToric) : width(width), height(height), isToric(isToric), cells(width, vector<Cell>(height)) {}

// Updates the grid to the next state
void Grid::update() {

    // Create a copy of the current state of the cells to store the new states
    vector<vector<Cell>> nextCells = cells;

    // Number of threads to use
    int numThreads = 3;
    int rowsPerThread = height / numThreads;

    vector<thread> threads;

    // Launch the threads

    for (int t = 0; t < numThreads; ++t) {
        int startRow = t * rowsPerThread;
        int endRow = (t == numThreads - 1) ? height : startRow + rowsPerThread;

        // Call the updateSection method in a thread
        threads.emplace_back(&Grid::updateSection, this, startRow, endRow, ref(nextCells));
    }

    // Wait for all threads to finish
    for (thread& th : threads) {

        if (th.joinable()) {
            th.join();
        }
    }

    // Update the main grid with the new states
    cells = nextCells;
}

// Converts the grid to a string representation
string Grid::gridToString() const {
    string result;

    for (int y = 0; y < getHeight(); ++y) {
        for (int x = 0; x < getWidth(); ++x) {
            result += isCellObstacle(x, y) ?  (isCellAlive(x,y) ? 'X' : 'x') : (isCellAlive(x, y) ? '1' : '0'); //**To look further, because nesting could make some problems
            result += ' '; // Add a space between each cell
        }
        result += '\n'; // Add a newline at the end of each row
    }
    return result;
}

// Updates a section of the grid
void Grid::updateSection(int startRow, int endRow, vector<vector<Cell>>& nextCells) {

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

// Displays the grid to the console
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

// Sets the state of a cell
void Grid::setCellState(int x, int y, bool state) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].setAlive(state);
    }
}

// Sets the obstacle state of a cell
void Grid::setCellObstacle(int x, int y, bool state) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        cells[x][y].SetObstacle(state);
    }
}

// Checks if a cell is alive
bool Grid::isCellAlive(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].isAlive();
    }
    return false;
}

// Checks if a cell is an obstacle
bool Grid::isCellObstacle(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return cells[x][y].IsObstacle();
    }
    return false;
}

// Counts the number of alive neighbors for a cell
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

// Counts the number of alive cells in the grid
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

// Counts the number of dead cells in the grid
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

// Merges another grid into this grid at a specified position
void Grid::fusionGrid(Grid &figure, int y, int x) {
    // Check if the figure is larger than the grid
    if (this->height < figure.getHeight() || this->width < figure.getWidth()) {

        cerr << "The figure is too large for the grid" << endl;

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