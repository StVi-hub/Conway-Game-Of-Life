#include <cassert>
#include "Cell.h"
#include "Grid.h"
#include "GameOfLife.h"
#include "SaveFile.h"
#include "Interface.h"
#include "iostream"
#include <sstream>

void test_Interface_getUserInput() {
    // Simulate user input
    std::istringstream input("test_save.txt\n10\n1\n100\n1\n");
    std::cin.rdbuf(input.rdbuf());

    auto [filename, maxIterations, useSFML, speed, isToric] = Interface::getUserInput();

    // Verify the user input
    assert(filename == "test_save.txt");
    assert(maxIterations == 10);
    assert(useSFML == 1);
    assert(speed == 100);
    assert(isToric == true);

    std::cout << "test_Interface_getUserInput: passed\n";
}

void test_Cell() {
    Cell cell;
    assert(!cell.isAlive());
    std::cout << "test_Cell: Initial state passed\n";
    assert(!cell.IsObstacle());
    std::cout << "test_Cell: Initial obstacle state passed\n";

    cell.setAlive(true);
    assert(cell.isAlive());
    std::cout << "test_Cell: setAlive passed\n";

    cell.SetObstacle(true);
    assert(cell.IsObstacle());
    std::cout << "test_Cell: SetObstacle passed\n";

    cell.setAlive(false);
    assert(!cell.isAlive());
    std::cout << "test_Cell: setAlive false passed\n";

    cell.SetObstacle(false);
    assert(!cell.IsObstacle());
    std::cout << "test_Cell: SetObstacle false passed\n";
}

void test_Grid() {
    Grid grid(10, 10, false);
    assert(grid.getWidth() == 10);
    std::cout << "test_Grid: getWidth passed\n";
    assert(grid.getHeight() == 10);
    std::cout << "test_Grid: getHeight passed\n";

    grid.setCellState(1, 1, true);
    assert(grid.isCellAlive(1, 1));
    std::cout << "test_Grid: setCellState passed\n";

    grid.setCellObstacle(1, 1, true);
    assert(grid.isCellObstacle(1, 1));
    std::cout << "test_Grid: setCellObstacle passed\n";

    grid.update();
    assert(grid.countAliveCells() == 1);
    std::cout << "test_Grid: update passed\n";

    grid.setCellState(1, 1, false);
    assert(!grid.isCellAlive(1, 1));
    std::cout << "test_Grid: setCellState false passed\n";

    grid.setCellObstacle(1, 1, false);
    assert(!grid.isCellObstacle(1, 1));
    std::cout << "test_Grid: setCellObstacle false passed\n";
}

void test_SaveFile() {
    Grid grid(10, 10, false);
    grid.setCellState(1, 1, true);
    grid.setCellObstacle(1, 1, true);

    SaveFile::save(grid, "test_save.txt");
    std::cout << "test_SaveFile: save passed\n";

    Grid loadedGrid(10, 10, false);
    SaveFile::load(loadedGrid, "test_save.txt");
    std::cout << "test_SaveFile: load passed\n";

    assert(loadedGrid.isCellAlive(1, 1));
    assert(loadedGrid.isCellObstacle(1, 1));
    std::cout << "test_SaveFile: isCellAlive and isCellObstacle passed\n";

    loadedGrid.setCellState(1, 1, false);
    loadedGrid.setCellObstacle(1, 1, false);
    SaveFile::save(loadedGrid, "test_save.txt");

    Grid reloadedGrid(10, 10, false);
    SaveFile::load(reloadedGrid, "test_save.txt");

    assert(!reloadedGrid.isCellAlive(1, 1));
    assert(!reloadedGrid.isCellObstacle(1, 1));
    std::cout << "test_SaveFile: reloadedGrid passed\n";
}

void test_GameOfLife() {
    GameOfLife game("test_save.txt", 10, 100, 1, false);
    assert(game.getSpeed() == 100);
    std::cout << "test_GameOfLife: getSpeed passed\n";
    assert(game.getcurrentIteration() == 0);
    std::cout << "test_GameOfLife: getcurrentIteration passed\n";

    game.setSpeed(200);
    assert(game.getSpeed() == 200);
    std::cout << "test_GameOfLife: setSpeed passed\n";

    game.togglePause();
    assert(game.isPaused());
    std::cout << "test_GameOfLife: togglePause passed\n";

    game.togglePause();
    assert(!game.isPaused());
    std::cout << "test_GameOfLife: togglePause false passed\n";

    game.update();
    assert(game.getcurrentIteration() == 1);
    std::cout << "test_GameOfLife: update passed\n";
}

void printGrid(const Grid& grid) {
    for (int y = 0; y < grid.getHeight(); ++y) {
        for (int x = 0; x < grid.getWidth(); ++x) {
            std::cout << (grid.isCellAlive(x, y) ? '1' : '0') << ' ';
        }
        std::cout << '\n';
    }
    std::cout << "---------------------\n";
}

void test_Glider() {
    Grid grid(5, 5, false);

    int initialState[5][5] = {
        {0, 0, 1, 0, 0},
        {1, 0, 1, 0, 0},
        {0, 1, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
    };

    for (int y = 0; y < 5; ++y) {  // Ensure y is within bounds
        for (int x = 0; x < 5; ++x) {  // Ensure x is within bounds
            grid.setCellState(x, y, initialState[y][x] == 1);
        }
    }

    std::cout << "Initial State:\n";
    printGrid(grid);

    GameOfLife game(grid, 6, 100, 1, false);
    for (int i = 0; i < 6; ++i) {
        game.update();
        std::cout << "Iteration " << i + 1 << ":\n";
        printGrid(game.getGrid());
    }

    int expectedState[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 0, 0, 0, 1},
        {0, 0, 1, 1, 1},
        {0, 0, 0, 0, 0},
    };

    for (int y = 0; y < 5; ++y) {  // Ensure y is within bounds
        for (int x = 0; x < 5; ++x) {  // Ensure x is within bounds
            assert(game.getGrid().isCellAlive(x, y) == (expectedState[y][x] == 1));
        }
    }
    std::cout << "test_Glider: Glider position after 6 iterations passed\n";
}

void test_Interface() {
    // This is more complex to test without user interaction or mocking
    // You can test the getUserInput method by simulating input
    // For simplicity, we will skip this in the example
}

int main() {
    test_Cell();
    test_Grid();
    test_SaveFile();
    test_GameOfLife();
    test_Glider();
    test_Interface();
    test_Interface_getUserInput();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}