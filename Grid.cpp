// Grid.cpp
#include "Grid.h"
#include <iostream>
#include <future>
#include <sstream>

//*Problem of nesting solved for update section
//**Problem nesting in grid to string

using namespace std;

Grid::Grid(int width, int height) : width(width), height(height), cells(width, vector<Cell>(height)) {}

void Grid::update() {
    // Création d'une copie initiale unique partagée par tous les threads
    std::vector<std::vector<Cell>> newCells = cells;

    int numTasks = 3; // Nombre de threads
    int rowsPerTask = height / numTasks; // Lignes par thread
    std::vector<std::future<void>> futures;

    // Lancement des threads pour traiter des sections distinctes
    for (int i = 0; i < numTasks; ++i) {
        int startRow = i * rowsPerTask;
        int endRow = (i == numTasks - 1) ? height : startRow + rowsPerTask;

        // Chaque thread met à jour une section de la grille
        futures.push_back(std::async(std::launch::async, [this, &newCells, startRow, endRow]() {
            for (int y = startRow; y < endRow; ++y) {
                for (int x = 0; x < width; ++x) {
                    if (isCellObstacle(x, y)) {
                        continue; // Ignore les obstacles
                    }

                    int aliveNeighbors = countAliveNeighbors(x, y);
                    bool isAlive = isCellAlive(x, y);

                    // Applique les règles du jeu
                    if (isAlive && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                        newCells[x][y].setAlive(false); // Meurt
                    } else if (!isAlive && aliveNeighbors == 3) {
                        newCells[x][y].setAlive(true); // Devient vivante
                    }
                }
            }
        }));
    }

    // Attendre que tous les threads aient terminé
    for (auto& future : futures) {
        future.get();
    }

    // Mise à jour de l'état principal (séquentielle)
    cells = newCells;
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

void Grid::updateSection(int startRow, int endRow) {
    std::vector<std::vector<Cell>> newCells = cells; // Create a copy of the current state

    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            if (isCellObstacle(x, y)) {
                continue; // Skip obstacle cells
            }

            int aliveNeighbors = countAliveNeighbors(x, y);
            bool isAlive = isCellAlive(x, y);

            if (isAlive && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                newCells[x][y].setAlive(false);
            } else if (!isAlive && aliveNeighbors == 3) {
                newCells[x][y].setAlive(true);
            }
        }
    }

    // Update the cells with the new state
    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            if (!isCellObstacle(x, y)) {
                cells[x][y] = newCells[x][y];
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
            int nx = (x + i + width) % width;
            int ny = (y + j + height) % height;
            if (isCellAlive(nx, ny)) {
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
    // Vérification des dimensions (pas plus grande que la grille)
    if (this->height < figure.getHeight() || this->width < figure.getWidth()) {
        std::cerr << "La figure est trop grande pour la grille" << std::endl;
        return;
    }

    // Parcours de toutes les cellules de la figure
    for (int i = 0; i < figure.getHeight(); ++i) {
        for (int j = 0; j < figure.getWidth(); ++j) {
            // Calcul pour la grille torique
            int a = (i + y) % this->width;
            int b = (j + x) % this->height;

            // Gestion des indices négatifs
            if (a < 0) a += this->width;
            if (b < 0) b += this->height;

            // Remplacement de l'etat des cellules de la grille
            bool cellAlive = figure.isCellAlive(j, i);
            bool cellObstacle = figure.isCellObstacle(j, i);

            cout << "Cellule " << b << " " << a << " " << cellAlive << endl; //Affichage des changements
            this->setCellState(a, b, cellAlive);
            this->setCellObstacle(a, b, cellObstacle);
        }
    }
}
