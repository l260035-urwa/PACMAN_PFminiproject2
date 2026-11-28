#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Maze.h"

class SaveGame {
public:
    static bool save(
        const std::string& filename,
        int score,
        int lives,
        sf::Vector2i playerPosition,
        const std::vector<sf::Vector2i>& ghostPositions,
        const Maze& maze
    );

    static bool load(
        const std::string& filename,
        int& score,
        int& lives,
        sf::Vector2i& playerPosition,
        std::vector<sf::Vector2i>& ghostPositions,
        Maze& maze
    );

    static void clear(const std::string& filename);
};