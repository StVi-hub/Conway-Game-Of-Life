#include "DebugGameOfLife.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <filesystem>
#include <fstream>

GameOfLife::GameOfLife(const std::string& filename, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(Grid(1, 1, isToric)), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0) {
    std::cout << "GameOfLife constructor called with filename: " << filename << ", maxIterations: " << maxIterations << ", speed: " << speed << ", useSFML: " << useSFML << ", isToric: " << isToric << std::endl;
    SaveFile::load(grid, filename);
}

GameOfLife::GameOfLife(const Grid& grid, int maxIterations, int speed, int useSFML, bool isToric)
    : grid(grid), maxIterations(maxIterations), speed(speed), useSFML(useSFML), paused(false), currentIteration(0) {
    std::cout << "GameOfLife constructor called with grid, maxIterations: " << maxIterations << ", speed: " << speed << ", useSFML: " << useSFML << ", isToric: " << isToric << std::endl;
}

void GameOfLife::run() {
    std::cout << "GameOfLife::run called" << std::endl;
    if (useSFML == 1) {
        runConsole();
    } else {
        runSFML();
    }
}

void GameOfLife::runSFML() {
    std::cout << "GameOfLife::runSFML called" << std::endl;
    Interface interface;
    interface.runSFML(*this);
}

void GameOfLife::runConsole() {
    std::cout << "GameOfLife::runConsole called" << std::endl;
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
    std::cout << "GameOfLife::setSpeed called with newSpeed: " << newSpeed << std::endl;
    speed = newSpeed > 0 ? newSpeed : speed;
}

int GameOfLife::getSpeed() const {
    std::cout << "GameOfLife::getSpeed called" << std::endl;
    return speed;
}

void GameOfLife::togglePause() {
    std::cout << "GameOfLife::togglePause called" << std::endl;
    paused = !paused;
}

bool GameOfLife::isPaused() const {
    std::cout << "GameOfLife::isPaused called" << std::endl;
    return paused;
}

void GameOfLife::update() {
    std::cout << "GameOfLife::update called" << std::endl;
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
    std::cout << "GameOfLife::getcurrentIteration called" << std::endl;
    return currentIteration;
}

int GameOfLife::getAliveCellCount() const {
    std::cout << "GameOfLife::getAliveCellCount called" << std::endl;
    return grid.countAliveCells();
}

int GameOfLife::getDeadCellCount() const {
    std::cout << "GameOfLife::getDeadCellCount called" << std::endl;
    return grid.countDeadCells();
}

const Grid& GameOfLife::getGrid() const {
    std::cout << "GameOfLife::getGrid called" << std::endl;
    return grid;
}

void GameOfLife::createFigure(const std::string& filename, const Interface& interface) {
    std::cout << "GameOfLife::createFigure called with filename: " << filename << std::endl;
    Grid figure(1, 1, grid.isToric);
    SaveFile::load(figure, filename);
    grid.fusionGrid(figure, interface.getYCursor(), interface.getXCursor());
}