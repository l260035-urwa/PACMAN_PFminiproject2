#pragma once
#include <SFML/Graphics.hpp>
#include<vector>
#include "Maze.h"
#include "Player.h"
class Ghost {
private: 
	static const int num_ghosts = 4;
	sf::Vector2i positions[num_ghosts];
	sf::Vector2i startpositions[num_ghosts];
	int directions[num_ghosts];
	int frameCounter = 0;
	int normalFramesPerMove = 10;
	int blueFramesPerMove = 16;
	float tileSize = 30.0f;
	int getOppositeDirection(int dir) const;
	//for bonus:distance map
	int distMap[21][19];
	bool showDistanceMap = false;

public:
	Ghost();
	void setPositions(const std::vector<sf::Vector2i>& start);
	void restorePositions(const std::vector<sf::Vector2i>& savedPositions);
	void resetPositions();
	void update(const Maze& maze, sf::Vector2i playerPos, bool& ghostBlue, sf::Clock& powerClock);
	bool checkCollisions(Player& player,const Maze& maze, bool& ghostBlue
	,sf::Vector2i oldPlayerPos, const sf::Vector2i oldGhostPos[num_ghosts], int& score);
	void draw(sf::RenderWindow& window, bool ghostBlue);
	void copyPositions(sf::Vector2i outPositions[num_ghosts]) const;
	//for bonus:distance map
	void buildDistanceMap(const Maze& maze, sf::Vector2i playerPos);
	void toggleDistanceMap();
	void drawDistanceMap(sf::RenderWindow& window, const sf::Font& font) const;
};