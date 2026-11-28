#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Maze
{
private:
    int rows = 0;
    int cols = 0;

    std::vector<std::vector<char>> mazeLayout;

    float tileSize = 30.0f;

    sf::Vector2i playerStart;
    std::vector<sf::Vector2i> ghostStarts;

public:
    bool loadFromFile(const std::string& filename);

    void draw(sf::RenderWindow& window);

    sf::Vector2i getPlayerStart() const;

    std::vector<sf::Vector2i> getGhostStarts() const;

    bool isWall(int col, int row) const;

    // FEATURE 4: PELLETS AND POWER PELLETS
    char collectPellet(int col, int row);
    int countPellets() const;

    // FEATURE 8: SAVE AND RESTORE MAZE
    const std::vector<std::vector<char>>& getLayout() const;

    void setLayout(const std::vector<std::vector<char>>& layout);
};