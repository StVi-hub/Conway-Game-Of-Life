// GameOfLife.cpp
#include "GameOfLife.h"
#include <chrono>
#include "Interface.h"
#include <thread>
#include <filesystem>
#include <fstream>
#include <iostream>

//** Some problems with the type of conversion of the values.

GameOfLife::GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(Grid(1, 1, isToric)), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0) {
    SaveFile::load(grid, filename);
}

// GameOfLife.cpp
GameOfLife::GameOfLife(const Grid& grid, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(grid), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0)
{}

void GameOfLife::run() {
    if (useSFML == 1) {
        runConsole();
    } else {
        runSFML();
    }
}

void GameOfLife::runSFML() {
    Interface interface;
    interface.runSFML(*this);
}

void GameOfLife::runConsole() {
    std::string outputDir = "output";
    int suffix = 1;

    while (std::filesystem::exists(outputDir)) {
        outputDir = "output_" + std::to_string(suffix);
        suffix++;
    }
    std::filesystem::create_directory(outputDir);

    for (int i = 0; i < maxIterations; ++i) {
        if (isPaused()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(getSpeed()));
            continue;
        }
        update();
        std::this_thread::sleep_for(std::chrono::milliseconds(getSpeed()));
        std::cout << "Iteration: " << getcurrentIteration() << std::endl;
        grid.display();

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



void GameOfLife::setSpeed(int newSpeed) {
    speed = newSpeed > 0 ? newSpeed : speed;
}

int GameOfLife::getSpeed() const {
    return speed;
}

void GameOfLife::togglePause() {
    paused = !paused;
}

bool GameOfLife::isPaused() const {
    return paused;
}

void GameOfLife::update() {
    if (currentIteration < maxIterations) {
        std::string currentState = grid.gridToString();
        if (!previousState.empty() && previousState == currentState) {
            paused = true; // Stop the simulation if the state is stable
        } else {
            previousState = currentState;
            grid.update();
            currentIteration++;
        }
    }
}
int GameOfLife::getcurrentIteration() const {
    return currentIteration;
}

int GameOfLife::getAliveCellCount() const {
    return grid.countAliveCells();
}

int GameOfLife::getDeadCellCount() const {
    return grid.countDeadCells();
}

const Grid& GameOfLife::getGrid() const {
    return grid;
}

void GameOfLife::createFigure(const std::string& filename, const Interface& interface) {
    Grid figure(1, 1, grid.isToric);
    SaveFile::load(figure, filename);
    grid.fusionGrid(figure, interface.getYCursor(), interface.getXCursor());
}