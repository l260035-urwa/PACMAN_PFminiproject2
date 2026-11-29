#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "Maze.h"
#include "Player.h"
#include "Ghost.h"
#include "Menu.h"
#include "SaveGame.h"

// FEATURE 7: GAME STATES
const int MENU = 0;
const int PLAYING = 1;
const int GAME_OVER = 2;


// FEATURE 7 AND 8: START A NEW GAME
void startNewGame(
    Maze& maze,
    Player& player,
    Ghost& ghosts,
    int& score,
    int& lives,
    int& remainingPellets,
    bool& ghostBlue,
    bool& isGameOver,
    bool& isWin,
    int& gameState,
    Menu& menu,
    sf::Clock& powerClock)
{
    if (!maze.loadFromFile("maze.txt")) {
        std::cerr << "ERROR: Could not reload maze.txt.\n";
        menu.showMessage("Could not load maze.");
        gameState = MENU;
        return;
    }

    player.setPosition(maze.getPlayerStart());
    ghosts.setPositions(maze.getGhostStarts());

    score = 0;
    lives = 3;
    remainingPellets = maze.countPellets();

    ghostBlue = false;
    isGameOver = false;
    isWin = false;

    powerClock.restart();

    SaveGame::clear("savegame.txt");

    menu.clearMessage();
    gameState = PLAYING;
}


// FEATURE 8: CONTINUE A SAVED GAME
void continueGame(
    Maze& maze,
    Player& player,
    Ghost& ghosts,
    int& score,
    int& lives,
    int& remainingPellets,
    bool& ghostBlue,
    bool& isGameOver,
    bool& isWin,
    int& gameState,
    Menu& menu,
    sf::Clock& powerClock)
{
    // Load the original maze first so the original
    // player and ghost starting positions are available.
    if (!maze.loadFromFile("maze.txt")) {
        menu.showMessage("Could not load maze.");
        return;
    }

    sf::Vector2i savedPlayerPosition;
    std::vector<sf::Vector2i> savedGhostPositions;

    // Load the saved game information.
    if (!SaveGame::load(
        "savegame.txt",
        score,
        lives,
        savedPlayerPosition,
        savedGhostPositions,
        maze))
    {
        menu.showMessage("No saved game");
        return;
    }

    // Restore the player's saved position.
    player.setPosition(savedPlayerPosition);

    // First restore the ghosts' original starting positions.
    ghosts.setPositions(maze.getGhostStarts());

    // Then restore their saved current positions.
    ghosts.restorePositions(savedGhostPositions);

    // Count only the pellets that remain in the saved maze.
    remainingPellets = maze.countPellets();

    // Power mode and movement directions are not saved.
    ghostBlue = false;

    isGameOver = false;
    isWin = false;

    powerClock.restart();

    menu.clearMessage();
    gameState = PLAYING;
}


// FEATURE 3,4,5,6, 7,bonus: HANDLE PLAYER INPUT
void handleInput(
    sf::RenderWindow& window,
    Player& player,
    Maze& maze,
    Ghost& ghosts,
    int& score,
    int& lives,
    int& remainingPellets,
    bool& ghostBlue,
    bool& isGameOver,
    bool& isWin,
    int& gameState,
    Menu& menu,
    sf::Clock& powerClock)
{
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
        else if (const auto* keyPressed =
            event->getIf<sf::Event::KeyPressed>())
        {
            sf::Keyboard::Key key = keyPressed->code;
            if (key == sf::Keyboard::Key::M) {
                ghosts.toggleDistanceMap();
            }
            // FEATURE 7: INPUT DEPENDS ON THE CURRENT GAME STATE
            switch (gameState)
            {
            case MENU:

                if (key == sf::Keyboard::Key::Up ||
                    key == sf::Keyboard::Key::W ||
                    key == sf::Keyboard::Key::Down ||
                    key == sf::Keyboard::Key::S)
                {
                    menu.handleInput(key);
                }
                else if (key == sf::Keyboard::Key::Enter)
                {
                    int selectedOption = menu.getSelectedOption();

                    if (selectedOption == 0) {
                        // New Game
                        startNewGame(
                            maze, player, ghosts,
                            score, lives, remainingPellets,
                            ghostBlue, isGameOver, isWin,
                            gameState, menu, powerClock);
                    }
                    else if (selectedOption == 1) {
                        // Continue
                        continueGame(
                            maze, player, ghosts,
                            score, lives, remainingPellets,
                            ghostBlue, isGameOver, isWin,
                            gameState, menu, powerClock);
                    }
                    else if (selectedOption == 2) {
                        // Exit
                        window.close();
                    }
                }

                break;


            case PLAYING:

                if (key == sf::Keyboard::Key::Escape)
                {
                    // FEATURE 8: SAVE THE CURRENT GAME
                    sf::Vector2i savedGhostArray[4];
                    ghosts.copyPositions(savedGhostArray);

                    std::vector<sf::Vector2i> savedGhostPositions;

                    for (int i = 0; i < 4; i++) {
                        savedGhostPositions.push_back(savedGhostArray[i]);
                    }

                    bool saved = SaveGame::save(
                        "savegame.txt",
                        score,
                        lives,
                        player.getPosition(),
                        savedGhostPositions,
                        maze);

                    if (saved) {
                        // Return to the main menu only after saving.
                        ghostBlue = false;
                        menu.clearMessage();
                        gameState = MENU;
                    }
                    else {
                        std::cerr << "Could not save the game.\n";
                    }
                }
                else if (!isGameOver && !isWin)
                {
                    // EXISTING PLAYER MOVEMENT CONTROLS
                    if (key == sf::Keyboard::Key::Up ||
                        key == sf::Keyboard::Key::W)
                    {
                        player.setDirection(1, maze);
                    }
                    else if (key == sf::Keyboard::Key::Down ||
                        key == sf::Keyboard::Key::S)
                    {
                        player.setDirection(2, maze);
                    }
                    else if (key == sf::Keyboard::Key::Left ||
                        key == sf::Keyboard::Key::A)
                    {
                        player.setDirection(3, maze);
                    }
                    else if (key == sf::Keyboard::Key::Right ||
                        key == sf::Keyboard::Key::D)
                    {
                        player.setDirection(4, maze);
                    }
                }

                break;


            case GAME_OVER:

                // FEATURE 7: ENTER RETURNS TO THE MAIN MENU
                if (key == sf::Keyboard::Key::Enter) {
                    menu.clearMessage();
                    gameState = MENU;
                }

                break;
            }
        }
    }
}


// FEATURE 3, 4, 5 AND 6: UPDATE GAME
void updateGame(
    Player& player,
    Maze& maze,
    Ghost& ghosts,
    int& score,
    int& remainingPellets,
    int& lives,
    bool& ghostBlue,
    sf::Clock& powerClock,
    bool& isGameOver,
    bool& isWin,
    int& gameState)
{
    // FEATURE 7: UPDATE DEPENDS ON THE CURRENT GAME STATE
    switch (gameState)
    {
    case MENU:
        // No gameplay updates while the menu is displayed.
        break;


    case PLAYING:
    {
        // No movement once the player wins or loses.
        if (isGameOver || isWin) {
            break;
        }

        sf::Vector2i oldPlayerPos = player.getPosition();

        sf::Vector2i oldGhostPos[4];
        ghosts.copyPositions(oldGhostPos);

        // EXISTING PLAYER MOVEMENT
        player.update(maze);

        // FEATURE 4: COLLECT PELLETS AND UPDATE SCORE
        sf::Vector2i pos = player.getPosition();

        char pellet = maze.collectPellet(pos.x, pos.y);

        if (pellet == '.') {
            score += 10;
            remainingPellets--;

            std::cout << "Normal pellet collected! Score: "
                << score << std::endl;
        }
        else if (pellet == 'O') {
            score += 50;
            remainingPellets--;

            ghostBlue = true;
            powerClock.restart();

            std::cout << "Power pellet collected! Score: "
                << score << std::endl;
        }

        // FEATURE 4: CHECK WIN CONDITION
        if (remainingPellets <= 0) {
            isWin = true;
            break;
        }

        // FEATURE 5 AND 6: CHECK COLLISIONS
        if (ghosts.checkCollisions(
            player, maze, ghostBlue,
            oldPlayerPos, oldGhostPos, score))
        {
            lives--;

            if (lives <= 0) {
                lives = 0;
                isGameOver = true;
            }

            break;
        }

        // EXISTING GHOST MOVEMENT
        ghosts.update(
            maze,
            player.getPosition(),
            ghostBlue,
            powerClock);

        // CHECK COLLISIONS AFTER GHOST MOVEMENT
        if (ghosts.checkCollisions(
            player, maze, ghostBlue,
            oldPlayerPos, oldGhostPos, score))
        {
            lives--;

            if (lives <= 0) {
                lives = 0;
                isGameOver = true;
            }

            std::cout << "Caught by ghost! Lives left: "
                << lives << '\n';
        }

        break;
    }


    case GAME_OVER:
        // No gameplay updates after the game ends.
        break;
    }

    // FEATURE 8: CLEAR THE SAVE FILE WHEN THE GAME ENDS
    if (gameState == PLAYING && (isGameOver || isWin)) {
        SaveGame::clear("savegame.txt");
        gameState = GAME_OVER;
    }
}


// FEATURE 2 AND 3: DRAW GAME
// FEATURE 5 AND 6: DRAW GHOSTS, SCORE, LIVES AND END MESSAGE
// FEATURE 7: DRAW DEPENDS ON THE CURRENT GAME STATE
void drawGame(
    sf::RenderWindow& window,
    Maze& maze,
    Player& player,
    Ghost& ghosts,
    bool ghostBlue,
    const sf::Font& font,
    int score,
    int lives,
    bool isGameOver,
    bool isWin,
    int gameState,
    Menu& menu)
{
    window.clear(sf::Color::Black);

    switch (gameState)
    {
    case MENU:

        // FEATURE 7: DRAW MAIN MENU
        menu.draw(window);

        break;


    case PLAYING:

        maze.draw(window);
        player.draw(window);
        ghosts.drawDistanceMap(window, font);
        ghosts.draw(window, ghostBlue);

        // EXISTING SCORE AND LIVES HUD
        {
            sf::Text hudText(font);

            hudText.setCharacterSize(22);
            hudText.setFillColor(sf::Color::White);

            hudText.setString(
                "Score: " + std::to_string(score) +
                "          Lives: " + std::to_string(lives));

            hudText.setPosition(sf::Vector2f(20.0f, 638.0f));

            window.draw(hudText);
        }

        break;


    case GAME_OVER:

        maze.draw(window);
        player.draw(window);
        ghosts.draw(window, ghostBlue);

        // EXISTING SCORE AND LIVES HUD
        {
            sf::Text hudText(font);

            hudText.setCharacterSize(22);
            hudText.setFillColor(sf::Color::White);

            hudText.setString(
                "Score: " + std::to_string(score) +
                "          Lives: " + std::to_string(lives));

            hudText.setPosition(sf::Vector2f(20.0f, 12.0f));

            window.draw(hudText);
        }

        // EXISTING GAME OVER / WIN DISPLAY
        {
            sf::RectangleShape overlay(sf::Vector2f(420.0f, 170.0f));

            overlay.setFillColor(sf::Color(0, 0, 0, 220));
            overlay.setOutlineThickness(3.0f);

            overlay.setOutlineColor(
                isWin ? sf::Color::Green : sf::Color::Red);

            overlay.setPosition(sf::Vector2f(75.0f, 280.0f));

            window.draw(overlay);

            sf::Text titleText(font);

            titleText.setCharacterSize(36);
            titleText.setFillColor(
                isWin ? sf::Color::Green : sf::Color::Red);

            titleText.setString(
                isWin ? "YOU WIN!" : "GAME OVER");

            titleText.setPosition(sf::Vector2f(175.0f, 295.0f));

            window.draw(titleText);

            sf::Text infoText(font);

            infoText.setCharacterSize(20);
            infoText.setFillColor(sf::Color::White);

            infoText.setString(
                "Final Score: " + std::to_string(score) +
                "\nPress Enter to return to Menu");

            infoText.setPosition(sf::Vector2f(135.0f, 355.0f));

            window.draw(infoText);
        }

        break;
    }

    window.display();
}


// MAIN FUNCTION
int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // CREATE GAME WINDOW
    sf::RenderWindow window(
        sf::VideoMode({ 570, 680 }),
        "PacMan");

    window.setFramerateLimit(60);

    // LOAD MAZE
    Maze maze;

    if (!maze.loadFromFile("maze.txt")) {
        std::cerr << "ERROR: Could not load maze.txt. "
            << "Game cannot start.\n";

        return 1;
    }

    // CREATE PLAYER
    Player player;
    player.setPosition(maze.getPlayerStart());

    // CREATE GHOSTS
    Ghost ghosts;
    ghosts.setPositions(maze.getGhostStarts());
    
    //build distance map :bonus
    ghosts.buildDistanceMap(maze, player.getPosition());

    // CREATE CLOCKS
    sf::Clock clock;
    sf::Clock powerClock;

    // GAME VARIABLES
    int lives = 3;
    int score = 0;
    int remainingPellets = maze.countPellets();

    bool ghostBlue = false;
    bool isGameOver = false;
    bool isWin = false;

    // FEATURE 7: ONE ACTIVE GAME STATE
    int gameState = MENU;

    // CREATE MENU
    Menu menu;

    // LOAD FONT FOR HUD
    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "WARNING! Couldn't load font for HUD.\n";
    }

    // MAIN GAME LOOP
    while (window.isOpen())
    {
        handleInput(
            window,
            player,
            maze,
            ghosts,
            score,
            lives,
            remainingPellets,
            ghostBlue,
            isGameOver,
            isWin,
            gameState,
            menu,
            powerClock);

        if (!window.isOpen()) {
            break;
        }

        updateGame(
            player,
            maze,
            ghosts,
            score,
            remainingPellets,
            lives,
            ghostBlue,
            powerClock,
            isGameOver,
            isWin,
            gameState);

        drawGame(
            window,
            maze,
            player,
            ghosts,
            ghostBlue,
            font,
            score,
            lives,
            isGameOver,
            isWin,
            gameState,
            menu);
    }

    return 0;
}