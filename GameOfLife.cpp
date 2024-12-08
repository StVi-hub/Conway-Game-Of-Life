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

void GameOfLife::run() {
    if (useSFML == 1) {
        runConsole();
    } else {
        runSFML();
    }
}

void GameOfLife::runSFML() {
    int windowWidth = grid.getWidth() * getCellSize();
    int windowHeight = grid.getHeight() * getCellSize();
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Game of Life Interface");

    // Start a separate thread for the compteur window
    std::thread compteurThread(&Interface::compteur, Interface(), std::ref(*this));

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                std::exit(0);
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                Interface().handleButtonPress(window, *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
                setYCursor((getYCursor() - 1 + getGrid().getHeight()) % getGrid().getHeight());
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
                setYCursor((getYCursor() + 1) % getGrid().getHeight());
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
                setXCursor((getXCursor() + 1) % getGrid().getWidth());
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                setXCursor((getXCursor() - 1 + getGrid().getWidth()) % getGrid().getWidth());
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
                createFigure("glider.txt");
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
                createFigure("forme_1.txt");
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B)) {
                createFigure("forme_2.txt");
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) {
                createFigure("forme_3.txt");
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::V)) {
                createFigure("vie.txt");
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::M)) {
                createFigure("mort.txt");
            }
        }

        if (clock.getElapsedTime().asMilliseconds() >= getSpeed()) {
            if (!isPaused()) {
                update();
            }
            clock.restart();
        }

        window.clear();
        draw(window);

        sf::RectangleShape cursor = createCursor();
        cursor.setPosition(getXCursor() * cellSize, getYCursor() * cellSize);
        window.draw(cursor);

        window.display();
    }

    // Wait for the compteur thread to finish
    if (compteurThread.joinable()) {
        compteurThread.join();
    }
}

void GameOfLife::runConsole() {
    std::string outputDir = "output";
    int suffix = 1;

    // Check if the directory already exists and create a new one with an incremented suffix if necessary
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

        // Save the grid state to a file
        //*** The output is not correct, because the obstacles are not displayed correctly.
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

void GameOfLife::createFigure(std::string filename) {
    auto figure = Grid(1,1, false);
    SaveFile::load(figure, filename);
    grid.fusionGrid(figure, getXCursor(), getYCursor());
};

sf::RectangleShape GameOfLife::createCursor() const{
    int cellSize = getCellSize();
    sf::RectangleShape cursor(sf::Vector2f(cellSize - 1, cellSize - 1));
    cursor.setFillColor(sf::Color::Blue);
    return cursor;
};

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

int GameOfLife::getCellSize() const {
    return cellSize;
}

void GameOfLife::setXCursor(int x) {
    this->xCursor = x;
}

void GameOfLife::setYCursor(int y) {
    this->yCursor = y;
}

int GameOfLife::getXCursor() const{
    return xCursor;
}

int GameOfLife::getYCursor() const{
    return yCursor;
}

void GameOfLife::draw(sf::RenderWindow& window) const {
    int width = grid.getWidth();
    int height = grid.getHeight();

    sf::VertexArray cells(sf::Quads, width * height * 4);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            int index = (x + y * width) * 4;
            sf::Color color = getCellColor(x, y);

            cells[index].position = sf::Vector2f(x * cellSize, y * cellSize);
            cells[index + 1].position = sf::Vector2f((x + 1) * cellSize, y * cellSize);
            cells[index + 2].position = sf::Vector2f((x + 1) * cellSize, (y + 1) * cellSize);
            cells[index + 3].position = sf::Vector2f(x * cellSize, (y + 1) * cellSize);

            cells[index].color = color;
            cells[index + 1].color = color;
            cells[index + 2].color = color;
            cells[index + 3].color = color;
        }
    }

    window.draw(cells);
}

sf::Color GameOfLife::getCellColor(int x, int y) const {
    if (grid.isCellAlive(x, y)) {
        return grid.isCellObstacle(x, y) ? sf::Color::Yellow : sf::Color::Green;
    } else {
        return grid.isCellObstacle(x, y) ? sf::Color::Red : sf::Color::Black;
    }
}