// GameOfLife.cpp
#include "GameOfLife.h"
#include <chrono>
#include "Interface.h"
#include <thread>
#include <filesystem>
#include <fstream>
#include <iostream>


// Constructor that initializes the GameOfLife object with a filename
GameOfLife::GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(Grid(1, 1, isToric)), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0) {
    SaveFile::load(grid, filename); // Load the grid from the file
}

// Constructor that initializes the GameOfLife object with a Grid object
GameOfLife::GameOfLife(const Grid& grid, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(grid), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0)
{}

// Runs the Game of Life simulation
void GameOfLife::run() {
    if (useSFML == 1) {
        runConsole(); // Run the console version
    } else {
        runSFML(); // Run the SFML version
    }
}

// Runs the SFML version of the simulation
void GameOfLife::runSFML() {
    Interface interface;
    interface.runSFML(*this); // Run the SFML interface
}

// Runs the console version of the simulation
void GameOfLife::runConsole() {
    std::string outputDir = "output";
    int suffix = 1;

    // Create a unique output directory
    while (std::filesystem::exists(outputDir)) {
        outputDir = "output_" + std::to_string(suffix);
        suffix++;
    }
    std::filesystem::create_directory(outputDir);

    // Iterate through the simulation steps
    for (int i = 0; i < maxIterations; ++i) {
        if (isPaused()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(getSpeed())); // Sleep if paused
            continue;
        }
        update(); // Update the grid
        std::this_thread::sleep_for(std::chrono::milliseconds(getSpeed())); // Sleep for the specified speed
        std::cout << "Iteration: " << getcurrentIteration() << std::endl;
        grid.display(); // Display the grid

        // Save the current state to a file
        std::ofstream outFile(outputDir + "/iteration_" + std::to_string(getcurrentIteration()) + ".txt");
        for (int y = 0; y < grid.getHeight(); ++y) {
            for (int x = 0; x < grid.getWidth(); ++x) {
                outFile << (grid.isCellObstacle(x, y) ? (grid.isCellAlive(x, y) ? 'X' : 'x') : (grid.isCellAlive(x, y) ? '1' : '0')) << ' ';
            }
            outFile << '\n';
        }
        outFile.close();
    }
}

// Sets the speed of the simulation
void GameOfLife::setSpeed(int newSpeed) {
    speed = newSpeed > 0 ? newSpeed : speed;
}

// Gets the speed of the simulation
int GameOfLife::getSpeed() const {
    return speed;
}

// Toggles the pause state of the simulation
void GameOfLife::togglePause() {
    paused = !paused;
}

// Checks if the simulation is paused
bool GameOfLife::isPaused() const {
    return paused;
}

// Updates the grid for the next iteration
void GameOfLife::update() {
    if (currentIteration < maxIterations) {
        std::string currentState = grid.gridToString();
        if (!previousState.empty() && previousState == currentState) {
            paused = true; // Stop the simulation if the state is stable (stable means no changes)
        } else {
            previousState = currentState;
            grid.update(); // Update the grid
            currentIteration++;
        }
    }
}

// Gets the current iteration number
int GameOfLife::getcurrentIteration() const {
    return currentIteration;
}

// Gets the count of alive cells in the grid
int GameOfLife::getAliveCellCount() const {
    return grid.countAliveCells();
}

// Gets the count of dead cells in the grid
int GameOfLife::getDeadCellCount() const {
    return grid.countDeadCells();
}

// Gets the grid object
const Grid& GameOfLife::getGrid() const {
    return grid;
}

// Creates a figure from a file and merges it into the grid
void GameOfLife::createFigure(const std::string& filename, const Interface& interface) {
    Grid figure(1, 1, grid.isToric);
    SaveFile::load(figure, filename); // Load the figure from the file
    grid.fusionGrid(figure, interface.getYCursor(), interface.getXCursor()); // Merge the figure into the grid
}