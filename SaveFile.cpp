#include "SaveFile.h"
#include <fstream>
#include <iostream>
#include <future>
//*** Problem that i still don't know how to solve neither understant the problem, is in line 10.

void SaveFile::save(const Grid& grid, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file");
    }

    file << grid.getWidth() << ' ' << grid.getHeight() << '\n';
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            if (grid.isCellObstacle(x, y)) {
                file << (grid.isCellAlive(x, y) ? 'X' : 'x');
            } else {
                file << (grid.isCellAlive(x, y) ? '1' : '0');
            }
            file << ' ';
        }
        file << '\n';
    }
}

void SaveFile::setCellStates(Grid& grid, const std::vector<std::vector<char>>& tempGrid, int startRow, int endRow, int width) const {
    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            char state = tempGrid[y][x];
            std::cout << "Setting cell (" << x << ", " << y << ") to state " << state << std::endl;
            if (state == '1') {
                grid.setCellState(x, y, true);
                grid.setCellObstacle(x, y, false);
            } else if (state == '0') {
                grid.setCellState(x, y, false);
                grid.setCellObstacle(x, y, false);
            } else if (state == 'X') {
                grid.setCellState(x, y, true);
                grid.setCellObstacle(x, y, true);
            } else if (state == 'x') {
                grid.setCellState(x, y, false);
                grid.setCellObstacle(x, y, true);
            }
        }
    }
}

void SaveFile::load(Grid& grid, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file for loading: " << filename << std::endl;
        return;
    }

    int width;
    int height;
    file >> width >> height;
    std::cout << "Grid dimensions: " << width << "x" << height << std::endl;
    grid = Grid(width, height);

    std::string line;
    std::getline(file, line); // consume the newline after dimensions

    // Read the grid data into a temporary structure
    std::vector<std::vector<char>> tempGrid(height, std::vector<char>(width));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            file >> tempGrid[y][x];
            file.ignore(1); // ignore the space
        }
    }

    file.close();

    // Print the temporary grid for debugging
    std::cout << "Temporary grid data:" << std::endl;
    for (const auto& row : tempGrid) {
        for (char cell : row) {
            std::cout << cell << ' ';
        }
        std::cout << std::endl;
    }

    // Use 3 async tasks to set the cell states
    int numTasks = 3;
    int rowsPerTask = height / numTasks;
    std::vector<std::future<void>> futures;

    SaveFile saveFileInstance; // Create an instance of SaveFile

    for (int i = 0; i < numTasks; ++i) {
        int startRow = i * rowsPerTask;
        int endRow = (i == numTasks - 1) ? height : startRow + rowsPerTask;
        futures.push_back(std::async(std::launch::async, [&saveFileInstance, &grid, &tempGrid, startRow, endRow, width]() {
            saveFileInstance.setCellStates(grid, tempGrid, startRow, endRow, width);
        }));
    }

    for (auto& future : futures) {
        future.get();
    }
}