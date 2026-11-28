//here we'llimplement that 5 sec timer when ghosts turn blue amnd it should turn ghostBlue false
// when time exceeds 5 secs
//we use manhattan distance =|x1-x2|+|y1-y2| this distance is along x axis /y axis
//chaser ghosts(0,2) use manhattan ditance
// wandarers(1,3) pick random open directions without reversing unless thats the only option
#include "Ghost.h"
#include<cstdlib>
#include<cmath>
Ghost::Ghost()
{
	for (int i = 0;i < num_ghosts;i++) {
		positions[i]=sf::Vector2i(0, 0);
		startpositions[i] = sf::Vector2i(0, 0);
		directions[i] = 0;
	}
}
void Ghost::setPositions(const std::vector<sf::Vector2i>& starts) {
	for (int i = 0;i < num_ghosts && i < static_cast<int>(starts.size());i++) {
		startpositions[i] = starts[i];
		positions[i] = starts[i];
		directions[i] = 0;
	}
}
void Ghost::resetPositions() {
	for (int i = 0;i < num_ghosts;i++){
		positions[i]=startpositions[i];
		directions[i] = 0;
	}
	frameCounter = 0;
}
void Ghost::copyPositions(sf::Vector2i outPositions[num_ghosts]) const {
	for (int i = 0;i < num_ghosts;i++)
		outPositions[i] = positions[i];
}
int Ghost::getOppositeDirection(int dir) const {
	if (dir == 1) return 2;//up to down
	if (dir == 2) return 1;//down to up
	if (dir == 3) return 4;//left to right
	if (dir == 4) return 3;//right to left
	return 0;
}

//part 3
void Ghost::update(const Maze& maze, sf::Vector2i playerPos, bool& ghostBlue, sf::Clock& powerClock)
{
    if (ghostBlue && powerClock.getElapsedTime().asSeconds() >= 5.0f)
        ghostBlue = false;//to end blue mode aftdr 5 secs
    int targetFrames = ghostBlue ? blueFramesPerMove : normalFramesPerMove;
    frameCounter++;
    if (frameCounter < targetFrames)
        return;

    frameCounter = 0;//this is to change speed oof ghost depending on its state

    // tiebreak priority-> Up, Left, Down, Right
    int dirOrder[4] = { 1, 3, 2, 4 };
    int dx[4] = { 0, -1, 0, 1 };
    int dy[4] = { -1, 0, 1, 0 };
    for (int i = 0; i < num_ghosts; i++)
    {
        int opposite = getOppositeDirection(directions[i]);
        int validDirs[4];
        int validCount = 0;

        // to findall possible directions except for the reverse direction
        for (int d = 0; d < 4; d++)
        {
            if (dirOrder[d] == opposite)
                continue;
            int nextX = positions[i].x + dx[d];
            int nextY = positions[i].y + dy[d];
            if (!maze.isWall(nextX, nextY))
            {
                validDirs[validCount] = dirOrder[d];
                validCount++;
            }
        }

        //if no open paths, reverse the direction
        if (validCount == 0 && opposite != 0)
        {
            int backX = positions[i].x;
            int backY = positions[i].y;
            if (opposite == 1) backY--;
            else if (opposite == 2) backY++;
            else if (opposite == 3) backX--;
            else if (opposite == 4) backX++;
            if (!maze.isWall(backX, backY))
            {
                validDirs[0] = opposite;
                validCount = 1;
            }
        }
        if (validCount == 0)
            continue;
        int chosenDir = 0;

        // chasers and wanderers(a property when ghost is blue
        if (!ghostBlue && (i == 0 || i == 2))
        {
            int minDist = 999999;
            for (int d = 0; d < 4; d++)
            {
                bool isValid = false;
                for (int v = 0; v < validCount; v++)
                {
                    if (validDirs[v] == dirOrder[d])
                        isValid = true;
                }
                if (!isValid)
                    continue;

                int nextX = positions[i].x + dx[d];
                int nextY = positions[i].y + dy[d];
                int dist = std::abs(nextX - playerPos.x) + std::abs(nextY - playerPos.y);

                // Strictly '<' preserves tie-breaking order (Up > Left > Down > Right)
                if (dist < minDist)
                {
                    minDist = dist;
                    chosenDir = dirOrder[d];
                }
            }
        }
        else
            chosenDir = validDirs[std::rand() % validCount];
        //moving ghost 1 cell in the chosen direction
        directions[i] = chosenDir;
        if (chosenDir == 1) positions[i].y--;
        else if (chosenDir == 2) positions[i].y++;
        else if (chosenDir == 3) positions[i].x--;
        else if (chosenDir == 4) positions[i].x++;
    }
}

//part 4
bool Ghost::checkCollisions(Player& player, const Maze& maze, bool& ghostBlue,
    sf::Vector2i oldPlayerPos, const sf::Vector2i oldGhostPos[num_ghosts], int& score)
{
    sf::Vector2i curPlayerPos = player.getPosition();
    for (int i = 0; i < num_ghosts; i++)
    {
        // Case 1: Both occupy the same tile
        bool sameCell = (curPlayerPos == positions[i]);

        // Case 2: Player and ghost traded tiles on the same step
        bool swappedCells = (curPlayerPos == oldGhostPos[i] && positions[i] == oldPlayerPos);

        if (sameCell || swappedCells)
        {
            if (ghostBlue)
            {
                // Eat blue ghost: +200 points and send ghost back to spawn
                score += 200;
                positions[i] = startpositions[i];
                directions[i] = 0;
            }
            else
            {
                // Caught by normal ghost: reset player and all ghosts
                ghostBlue = false;
                player.setPosition(maze.getPlayerStart());
                resetPositions();
                return true; // Tells updateGame() to deduct 1 life
            }
        }
    }
    return false;
}

void Ghost::draw(sf::RenderWindow& window, bool ghostBlue)
{
    sf::Color ghostColors[num_ghosts] = {
        sf::Color::Red,
        sf::Color::Magenta,
        sf::Color::Cyan,
        sf::Color(255, 165, 0)
    };

    sf::CircleShape shape(12.0f);

    for (int i = 0; i < num_ghosts; i++)
    {
        shape.setPosition(sf::Vector2f(
            positions[i].x * tileSize + 3.0f,
            positions[i].y * tileSize + 3.0f
        ));

        if (ghostBlue)
            shape.setFillColor(sf::Color::Blue);
        else
            shape.setFillColor(ghostColors[i]);

        window.draw(shape);
    }
}