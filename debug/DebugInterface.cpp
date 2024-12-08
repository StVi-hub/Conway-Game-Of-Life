#include "DebugInterface.h"
#include "DebugGameOfLife.h"
#include <iostream>
#include <fstream>
#include <tuple>
#include <format>
#include <thread>

using namespace std;

std::tuple<std::string, int, int, int, bool> Interface::getUserInput() {
    string filename;
    int maxIterations;
    int useSFML;
    int speed;
    bool isToric;

    cout << "Interface::getUserInput called" << endl;

    // Verify filename
    while (true) {
        cout << "Enter the filename to load the grid from: " << endl;
        cout.flush();
        getline(cin, filename);

        ifstream file(filename);
        if (file.is_open()) {
            file.close();
            break;
        }
        cerr << "Invalid filename. Please try again." << endl;
        cin.clear();
    }

    // Verify maxIterations
    while (true) {
        cout << "Enter the max number of iterations: " << endl;
        cin >> maxIterations;
        if (cin.fail() || maxIterations <= 0) {
            cerr << "Invalid number of iterations. Please enter a positive integer." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    // Verify useSFML
    while (true) {
        cout << "Choose output method (1 for console, 2 for SFML): " << endl;
        cin >> useSFML;
        if (cin.fail() || (useSFML != 1 && useSFML != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Invalid option. Please enter 1 for console or 2 for SFML." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    // Verify speed
    while (true) {
        cout << "Enter the speed in milliseconds: " << endl;
        cin >> speed;
        if (cin.fail() || speed <= 0) {
            cerr << "Invalid speed. Please enter a positive integer." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    // Verify toric option
    while (true) {
        cout << "Choose grid type (1 for toric, 2 for normal): " << endl;
        int toricOption;
        cin >> toricOption;
        if (cin.fail() || (toricOption != 1 && toricOption != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Invalid option. Please enter 1 for toric or 2 for normal." << endl;
        } else {
            isToric = (toricOption == 1);
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    cout << "Interface::getUserInput completed" << endl;
    return make_tuple(filename, maxIterations, useSFML, speed, isToric);
}

void Interface::Interaction() {
    cout << "Interface::Interaction called" << endl;
    auto [filename, maxIterations, useSFML, speed, isToric] = getUserInput();
    GameOfLife game(filename, maxIterations, speed, useSFML, isToric);
    game.run();
    cout << "Interface::Interaction completed" << endl;
}

void Interface::createButtons() const {
    cout << "Interface::createButtons called" << endl;
    slowButton.setRadius(25);
    slowButton.setPosition(sf::Vector2f(50, 315));
    slowButton.setFillColor(sf::Color::Cyan);

    speedButton.setRadius(25);
    speedButton.setPosition(sf::Vector2f(150, 315));
    speedButton.setFillColor(sf::Color::Blue);

    pauseButton.setRadius(25);
    pauseButton.setPosition(sf::Vector2f(250, 315));
    pauseButton.setFillColor(sf::Color::Magenta);
    cout << "Interface::createButtons completed" << endl;
}

void Interface::drawButtons(sf::RenderWindow& window) const {
    cout << "Interface::drawButtons called" << endl;
    window.draw(slowButton);
    window.draw(speedButton);
    window.draw(pauseButton);
    cout << "Interface::drawButtons completed" << endl;
}

void Interface::handleButtonPress(sf::RenderWindow& window, GameOfLife& game) const {
    cout << "Interface::handleButtonPress called" << endl;
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    if (slowButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.setSpeed(game.getSpeed() + 100); // Slow down
    } else if (speedButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.setSpeed(game.getSpeed() - 100); // Speed up
    } else if (pauseButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.togglePause(); // Pause/Resume
    }
    cout << "Interface::handleButtonPress completed" << endl;
}

void Interface::drawText(sf::RenderWindow& window, const GameOfLife& game, const sf::Font& font) const {
    cout << "Interface::drawText called" << endl;
    sf::Text iterationText;
    iterationText.setFont(font);
    iterationText.setCharacterSize(24);
    iterationText.setFillColor(sf::Color::White);
    iterationText.setPosition(10, 10);
    iterationText.setString(std::format("Current iteration: {}", game.getcurrentIteration()));

    sf::Text speedText;
    speedText.setFont(font);
    speedText.setCharacterSize(24);
    speedText.setFillColor(sf::Color::White);
    speedText.setPosition(10, 50);
    speedText.setString(std::format("Speed: {}", game.getSpeed()));

    sf::Text pausedText;
    pausedText.setFont(font);
    pausedText.setCharacterSize(24);
    pausedText.setFillColor(sf::Color::White);
    pausedText.setPosition(10, 90);
    pausedText.setString(string("Paused: ") + (game.isPaused() ? "Yes" : "No"));

    sf::Text aliveCellsText;
    aliveCellsText.setFont(font);
    aliveCellsText.setCharacterSize(24);
    aliveCellsText.setFillColor(sf::Color::White);
    aliveCellsText.setPosition(10, 130);
    aliveCellsText.setString(std::format("Alive cells: {}", game.getAliveCellCount()));

    sf::Text deadCellsText;
    deadCellsText.setFont(font);
    deadCellsText.setCharacterSize(24);
    deadCellsText.setFillColor(sf::Color::White);
    deadCellsText.setPosition(10, 170);
    deadCellsText.setString(std::format("Dead cells: {}", game.getDeadCellCount()));

    sf::Text instructionsText;
    instructionsText.setFont(font);
    instructionsText.setCharacterSize(24);
    instructionsText.setFillColor(sf::Color::White);
    instructionsText.setPosition(10, 210);
    instructionsText.setString("Press the cyan button to slow down,\n"
                               "the blue button to speed up,\n"
                               "and the magenta button to pause/resume.");

    window.draw(iterationText);
    window.draw(speedText);
    window.draw(pausedText);
    window.draw(aliveCellsText);
    window.draw(deadCellsText);
    window.draw(instructionsText);
    cout << "Interface::drawText completed" << endl;
}

void Interface::compteur(GameOfLife& game) const {
    cout << "Interface::compteur called" << endl;
    sf::RenderWindow dataWindow(sf::VideoMode(500, 400), "Game of Life Data");
    createButtons();
    sf::Font font;
    if (!font.loadFromFile("ARLRDBD.TTF")) {
        cerr << "Error loading font" << endl;
        return;
    }

    while (dataWindow.isOpen()) {
        handleEvents(dataWindow, game);
        dataWindow.clear();
        drawText(dataWindow, game, font);
        drawButtons(dataWindow);
        dataWindow.display();
    }
    cout << "Interface::compteur completed" << endl;
}

void Interface::handleEvents(sf::RenderWindow& window, GameOfLife& game) const {
    cout << "Interface::handleEvents called" << endl;
    sf::Event event{};
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::MouseButtonPressed) {
            handleButtonPress(window, game);
        }
    }
    cout << "Interface::handleEvents completed" << endl;
}

void Interface::runSFML(GameOfLife& game) {
    cout << "Interface::runSFML called" << endl;
    int windowWidth = game.getGrid().getWidth() * cellSize;
    int windowHeight = game.getGrid().getHeight() * cellSize;
    sf::RenderWindow window(sf::VideoMode(windowWidth, windowHeight), "Game of Life Interface");

    std::thread compteurThread(&Interface::compteur, this, std::ref(game));

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                std::exit(0);
            }
            if (event.type == sf::Event::MouseButtonPressed) {
                handleButtonPress(window, game);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
                yCursor = (yCursor - 1 + game.getGrid().getHeight()) % game.getGrid().getHeight();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
                yCursor = (yCursor + 1) % game.getGrid().getHeight();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
                xCursor = (xCursor + 1) % game.getGrid().getWidth();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                xCursor = (xCursor - 1 + game.getGrid().getWidth()) % game.getGrid().getWidth();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
                game.createFigure("glider.txt", *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
                game.createFigure("forme_1.txt", *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::B)) {
                game.createFigure("forme_2.txt", *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) {
                game.createFigure("forme_3.txt", *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::V)) {
                game.createFigure("vie.txt", *this);
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::M)) {
                game.createFigure("mort.txt", *this);
            }
        }

        if (clock.getElapsedTime().asMilliseconds() >= game.getSpeed()) {
            if (!game.isPaused()) {
                game.update();
            }
            clock.restart();
        }

        window.clear();
        draw(window, game);

        sf::RectangleShape cursor = createCursor(game);
        cursor.setPosition(xCursor * cellSize, yCursor * cellSize);
        window.draw(cursor);

        window.display();
    }

    if (compteurThread.joinable()) {
        compteurThread.join();
    }
    cout << "Interface::runSFML completed" << endl;
}

void Interface::draw(sf::RenderWindow& window, const GameOfLife& game) const {
    cout << "Interface::draw called" << endl;
    int width = game.getGrid().getWidth();
    int height = game.getGrid().getHeight();

    sf::VertexArray cells(sf::Quads, width * height * 4);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            int index = (x + y * width) * 4;
            sf::Color color = getCellColor(game, x, y);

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
    cout << "Interface::draw completed" << endl;
}

sf::Color Interface::getCellColor(const GameOfLife& game, int x, int y) const {
    cout << "Interface::getCellColor called" << endl;
    if (game.getGrid().isCellAlive(x, y)) {
        return game.getGrid().isCellObstacle(x, y) ? sf::Color::Yellow : sf::Color::Green;
    } else {
        return game.getGrid().isCellObstacle(x, y) ? sf::Color::Red : sf::Color::Black;
    }
}

int Interface::getCellSize() const {
    cout << "Interface::getCellSize called" << endl;
    return cellSize;
}

sf::RectangleShape Interface::createCursor(const GameOfLife& game) const {
    cout << "Interface::createCursor called" << endl;
    int cellSize = getCellSize();
    sf::RectangleShape cursor(sf::Vector2f(cellSize - 1, cellSize - 1));
    cursor.setFillColor(sf::Color::Blue);
    return cursor;
}

void Interface::setXCursor(int x) {
    cout << "Interface::setXCursor called with x: " << x << endl;
    xCursor = x;
}

void Interface::setYCursor(int y) {
    cout << "Interface::setYCursor called with y: " << y << endl;
    yCursor = y;
}

void Interface::setCellSize(int size) {
    cout << "Interface::setCellSize called with size: " << size << endl;
    cellSize = size;
}