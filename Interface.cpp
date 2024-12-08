#include "Interface.h"
#include "GameOfLife.h"
#include <iostream>
#include <fstream>
#include <tuple>
#include <format>

//*** Code with 18 problems of optimization 4 critics and 14 remarks
//** Almost all the problems were solved,
using namespace std;


std::tuple<std::string, int, int, int, bool> Interface::getUserInput() {
    string filename;
    int maxIterations;
    int useSFML;
    int speed;
    bool isToric;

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
            isToric = toricOption;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    return make_tuple(filename, maxIterations, useSFML, speed, isToric);
}

void Interface::Interaction() {
    auto [filename, maxIterations, useSFML, speed, isToric] = getUserInput();
    GameOfLife game(filename, maxIterations, speed, useSFML, isToric);
    game.run();
}

void Interface::createButtons() const{
    slowButton.setRadius(25);
    slowButton.setPosition(sf::Vector2f(50, 315));
    slowButton.setFillColor(sf::Color::Cyan);

    speedButton.setRadius(25);
    speedButton.setPosition(sf::Vector2f(150, 315));
    speedButton.setFillColor(sf::Color::Blue);

    pauseButton.setRadius(25);
    pauseButton.setPosition(sf::Vector2f(250, 315));
    pauseButton.setFillColor(sf::Color::Magenta);
}

void Interface::drawButtons(sf::RenderWindow& window) const {
    window.draw(slowButton);
    window.draw(speedButton);
    window.draw(pauseButton);
}

void Interface::handleKeyPress(GameOfLife& game) const {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        game.togglePause();
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::G)) {
        game.togglePause();
        int x = 0;
        int y = 0;
        cout << "Positionner la figure avec les fleches puis faire 'entrer'" << endl;
        bool positionnement = true;
        while(positionnement) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
                positionnement = false;
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
                y -= 1;
                y = y % game.getGrid().getHeight();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
                y += 1;
                y = y % game.getGrid().getHeight();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
                x += 1;
                x = x % game.getGrid().getWidth();
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
                x -= 1;
                x = x % game.getGrid().getWidth();
            }
            game.setXCursor(x);
            game.setYCursor(y);
        }
    }
}


void Interface::handleButtonPress(sf::RenderWindow& window, GameOfLife& game) const {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);

    if (slowButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.setSpeed(game.getSpeed() + 100); // Slow down
    } else if (speedButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.setSpeed(game.getSpeed() - 100); // Speed up
    } else if (pauseButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
        game.togglePause(); // Pause/Resume
    }
}

void Interface::drawText(sf::RenderWindow& window, const GameOfLife& game, const sf::Font& font) const {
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
    speedText.setString(std::format("Speed: {}" ,game.getSpeed()));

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
}

void Interface::compteur(GameOfLife& game) const {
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
}

void Interface::handleEvents(sf::RenderWindow& window, GameOfLife& game) const {
    sf::Event event{};
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::MouseButtonPressed) {
            handleButtonPress(window, game);
        }
    }
}