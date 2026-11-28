#include "SaveGame.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool SaveGame::save(
    const std::string& filename,
    int score,
    int lives,
    sf::Vector2i playerPosition,
    const std::vector<sf::Vector2i>& ghostPositions,
    const Maze& maze
) {
    if (ghostPositions.size() != 4) {
        std::cerr << "Error: Exactly four ghost positions are required.\n";
        return false;
    }

    const auto& layout = maze.getLayout();

    if (layout.size() != 21) {
        std::cerr << "Error: Maze must contain 21 rows.\n";
        return false;
    }

    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open save file.\n";
        return false;
    }

    // Line 1: Score and lives
    file << score << " " << lives << "\n";

    // Line 2: Player row and column
    file << playerPosition.y << " " << playerPosition.x << "\n";

    // Line 3: Four ghost row and column positions
    for (const auto& ghost : ghostPositions) {
        file << ghost.y << " " << ghost.x << " ";
    }
    file << "\n";

    // Lines 4-24: Current maze layout
    for (const auto& row : layout) {
        if (row.size() != 19) {
            std::cerr << "Error: Maze must contain 19 columns.\n";
            return false;
        }

        for (char cell : row) {
            file << cell;
        }

        file << "\n";
    }

    file.close();
    return true;
}


bool SaveGame::load(
    const std::string& filename,
    int& score,
    int& lives,
    sf::Vector2i& playerPosition,
    std::vector<sf::Vector2i>& ghostPositions,
    Maze& maze
) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    std::string line;
    int loadedScore, loadedLives;

    // Read line 1: Score and lives
    if (!std::getline(file, line)) {
        return false;
    }

    std::istringstream firstLine(line);

    if (!(firstLine >> loadedScore >> loadedLives)) {
        return false;
    }

    // Read line 2: Player row and column
    int playerRow, playerCol;

    if (!std::getline(file, line)) {
        return false;
    }

    std::istringstream secondLine(line);

    if (!(secondLine >> playerRow >> playerCol)) {
        return false;
    }

    // Read line 3: Four ghost positions
    if (!std::getline(file, line)) {
        return false;
    }

    std::istringstream thirdLine(line);
    std::vector<sf::Vector2i> loadedGhosts;

    for (int i = 0; i < 4; i++) {
        int ghostRow, ghostCol;

        if (!(thirdLine >> ghostRow >> ghostCol)) {
            return false;
        }

        loadedGhosts.push_back(sf::Vector2i(ghostCol, ghostRow));
    }

    // Read lines 4-24: Maze layout
    std::vector<std::vector<char>> loadedLayout;

    for (int row = 0; row < 21; row++) {
        if (!std::getline(file, line)) {
            return false;
        }

        if (line.length() != 19) {
            return false;
        }

        std::vector<char> mazeRow;

        for (char cell : line) {
            mazeRow.push_back(cell);
        }

        loadedLayout.push_back(mazeRow);
    }

    // Restore the saved information
    maze.setLayout(loadedLayout);

    score = loadedScore;
    lives = loadedLives;
    playerPosition = sf::Vector2i(playerCol, playerRow);
    ghostPositions = loadedGhosts;

    return true;
}


void SaveGame::clear(const std::string& filename) {
    std::ofstream file(filename, std::ios::trunc);

    if (!file.is_open()) {
        std::cerr << "Error: Could not clear save file.\n";
    }

    file.close();
}