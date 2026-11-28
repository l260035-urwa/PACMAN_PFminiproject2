
#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <vector>
#include<cstdlib>
#include<ctime>

#include "Maze.h"
#include "Player.h"
#include "Ghost.h"

// FEATURE 3: PLAYER INPUT
void handleInput(
    sf::RenderWindow& window,
    Player& player,
     Maze& maze, Ghost& ghosts, int& score, int& lives,
    int& remainingPellets, bool& ghostBlue, bool& isGameOver, bool& isWin)
{
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        else if (const auto* keyPressed=event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
                window.close();
            else if (keyPressed->code == sf::Keyboard::Key::R && (isGameOver || isWin))
            { //ull game reset
                maze.loadFromFile("maze.txt");
                player.setPosition(maze.getPlayerStart());
                player.setDirection(0, maze);
                ghosts.setPositions(maze.getGhostStarts());
                score = 0;
                lives = 3;
                remainingPellets = maze.countPellets();
                ghostBlue = false;
                isGameOver = false;
                isWin = false;
            }
            else if (!isGameOver && !isWin) 
            {
                if (keyPressed->code == sf::Keyboard::Key::Up || keyPressed->code == sf::Keyboard::Key::W)
                    player.setDirection(1, maze);
                else if (keyPressed->code == sf::Keyboard::Key::Down || keyPressed->code == sf::Keyboard::Key::S)
                    player.setDirection(2, maze);
                else if (keyPressed->code == sf::Keyboard::Key::Left || keyPressed->code == sf::Keyboard::Key::A)
                    player.setDirection(3, maze);
                else if (keyPressed->code == sf::Keyboard::Key::Right || keyPressed->code == sf::Keyboard::Key::D)
                    player.setDirection(4, maze);
            }
        }
    }
}

// FEATURE 3: UPDATE PLAYER MOVEMENT
//Featuure 4 :edited to modify maze,update score,pelletcounter,activate ghost turning blue and restating timer
//for feature 5 ghosts,lives,ghostblue added
//for feature 6 to stop game when game over or player wins we add bool for both
void updateGame(Player& player, Maze& maze,Ghost& ghosts,int& score,int& remainingPellets,
    int& lives, bool& ghostBlue, sf::Clock& powerClock, bool& isGameOver,bool& isWin)
{
    //no need for udating movement once game over or win
    if (isGameOver || isWin)
        return;
    sf::Vector2i oldPlayerPos = player.getPosition();
    sf::Vector2i oldGhostPos[4];
    ghosts.copyPositions(oldGhostPos);
    player.update(maze);
    //now we'll get te position of pacman and chck if it has collected pellet and then update score accordingly
    sf::Vector2i pos = player.getPosition();
    char pellet = maze.collectPellet(pos.x, pos.y);
    if (pellet == '.') {
        score += 10;
        remainingPellets--;
        std::cout << "Normal pellet collected! Score: "<<score<<std::endl;
    }
    else if (pellet == 'O') {
        score += 50;
        remainingPellets--;
        ghostBlue = true;
        powerClock.restart();
        std::cout<<"Power pellet collected! Score: " << score << std::endl;
    }
    if (remainingPellets <= 0)
    {
        isWin = true;
        return;
    }
    //check collisions after ghost moves
    if (ghosts.checkCollisions(player, maze, ghostBlue, oldPlayerPos,oldGhostPos, score)) {
        lives--;
        if (lives <= 0)
            isGameOver = true;
        return;
    }
    ghosts.update(maze, player.getPosition(), ghostBlue, powerClock);
    if (ghosts.checkCollisions(player, maze, ghostBlue, oldPlayerPos, oldGhostPos, score))
    {
        lives--;
        if (lives <= 0)
        {
            lives = 0;
            isGameOver = true;
        }
        std::cout << "Caught by ghost! Lives left: " << lives << '\n';
    }
}

// FEATURE 2 AND 3: DRAW GAME
//updated for feature 5,6
void drawGame(
    sf::RenderWindow& window,
    Maze& maze,
    Player& player,
    Ghost& ghosts,
    bool ghostBlue, const sf::Font& font,int score, int lives,
    bool isGameOver, bool isWin)
{
    window.clear(sf::Color::Black);
    maze.draw(window);
    player.draw(window);
    ghosts.draw(window, ghostBlue);

    // draw bottom HUD strip with Score and Lives
    //tells whether game over or you win and tell final score and tell 
    // instructions for to press R to restart or Esc to exit
    sf::Text hudText(font);
    hudText.setCharacterSize(22);
    hudText.setFillColor(sf::Color::White);
    hudText.setString("Score: " + std::to_string(score) + "          Lives: " + std::to_string(lives));
    hudText.setPosition(sf::Vector2f(20.0f, 638.0f));
    window.draw(hudText);

    //draw game over or You Win 
    if (isGameOver || isWin)
    {
        sf::RectangleShape overlay(sf::Vector2f(420.0f, 170.0f));
        overlay.setFillColor(sf::Color(0, 0, 0, 220));
        overlay.setOutlineThickness(3.0f);
        overlay.setOutlineColor(isWin ? sf::Color::Green : sf::Color::Red);
        overlay.setPosition(sf::Vector2f(75.0f, 230.0f));
        window.draw(overlay);
        sf::Text titleText(font);
        titleText.setCharacterSize(36);
        titleText.setFillColor(isWin ? sf::Color::Green : sf::Color::Red);
        titleText.setString(isWin ? "YOU WIN!" : "GAME OVER");
        titleText.setPosition(sf::Vector2f(175.0f, 245.0f));
        window.draw(titleText);

        sf::Text infoText(font);
        infoText.setCharacterSize(20);
        infoText.setFillColor(sf::Color::White);
        infoText.setString("Final Score: " + std::to_string(score) + "\nPress R to Restart or Esc to Exit");
        infoText.setPosition(sf::Vector2f(135.0f, 305.0f));
        window.draw(infoText);
    }

    window.display();
}
   


int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    // Create game window
    sf::RenderWindow window(
        sf::VideoMode({ 570, 680 }),
        "PacMan");
    window.setFramerateLimit(60);
    // Load maze from maze.txt
    Maze maze;
    if (!maze.loadFromFile("maze.txt"))
    {
        std::cerr << "ERROR: Could not load maze.txt. Game cannot start.\n";
        return 1;
    }
    // Create player at the P position
    Player player;

    player.setPosition(maze.getPlayerStart());
    Ghost ghosts;
    ghosts.setPositions(maze.getGhostStarts());
   
    sf::Clock clock;
    sf::Clock powerClock;
    int lives = 3;
    int score = 0;
    int remainingPellets = maze.countPellets();
    bool ghostBlue = false;
    sf::Font font;//this part loads a font for numbers and txt to be seen on screen
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))//this is feature 6
        std::cerr << "WARNING! couldnt load font for HUD.\n";
    bool isGameOver = false;
    bool isWin = false;
    //main loop
    while (window.isOpen())
    {
        handleInput(window, player, maze,ghosts,score,lives,remainingPellets,ghostBlue,isGameOver,isWin);

        if (!window.isOpen())
            break;

        updateGame(player, maze,ghosts,score,remainingPellets,lives, ghostBlue,powerClock,isGameOver,isWin);

        drawGame(window, maze, player,ghosts,ghostBlue,font,score,lives,isGameOver,isWin);
    }

    return 0;
}
