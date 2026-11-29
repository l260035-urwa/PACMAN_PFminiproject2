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
// FEATURE 8: RESTORE SAVED GHOST POSITIONS
void Ghost::restorePositions(
    const std::vector<sf::Vector2i>& savedPositions)
{
    if (savedPositions.size() != 4) {
        return;
    }

    for (int i = 0; i < num_ghosts; i++) {
        positions[i] = savedPositions[i];
        directions[i] = 0;
    }

    frameCounter = 0;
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

    //bonus
    buildDistanceMap(maze, playerPos);
    //bonus end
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
                int dist = 0;
                if (i == 0)
                {
                    // Smart Ghost 0: uses walking distance map around walls
                    dist = distMap[nextY][nextX];
                }
                else
                {
                    // Ghost 2: uses straight-line Manhattan distance
                    dist = std::abs(nextX - playerPos.x) + std::abs(nextY - playerPos.y);
                }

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
    sf::Color ghostColors[4] = {
        sf::Color::Red,
        sf::Color(255, 105, 180),
        sf::Color::Cyan,
        sf::Color(255, 165, 0)
    };

    for (int i = 0; i < num_ghosts; i++)
    {
        float x = positions[i].x * tileSize;
        float y = positions[i].y * tileSize + 50.0f;

        // Use blue colour during power mode
        sf::Color bodyColor = ghostBlue
            ? sf::Color::Blue
            : ghostColors[i];

        // Create the classic Pac-Man ghost body
        sf::ConvexShape ghostBody;
        ghostBody.setPointCount(13);

        ghostBody.setPoint(0, sf::Vector2f(1, 27));
        ghostBody.setPoint(1, sf::Vector2f(1, 12));
        ghostBody.setPoint(2, sf::Vector2f(4, 6));
        ghostBody.setPoint(3, sf::Vector2f(9, 2));
        ghostBody.setPoint(4, sf::Vector2f(15, 0));
        ghostBody.setPoint(5, sf::Vector2f(21, 2));
        ghostBody.setPoint(6, sf::Vector2f(26, 6));
        ghostBody.setPoint(7, sf::Vector2f(29, 12));
        ghostBody.setPoint(8, sf::Vector2f(29, 27));
        ghostBody.setPoint(9, sf::Vector2f(22, 22));
        ghostBody.setPoint(10, sf::Vector2f(15, 27));
        ghostBody.setPoint(11, sf::Vector2f(8, 22));
        ghostBody.setPoint(12, sf::Vector2f(1, 27));

        ghostBody.setFillColor(bodyColor);
        ghostBody.setPosition(sf::Vector2f(x, y));

        window.draw(ghostBody);

        // Draw the two white eyes
        sf::CircleShape leftEye(4.0f);
        sf::CircleShape rightEye(4.0f);

        leftEye.setFillColor(sf::Color::White);
        rightEye.setFillColor(sf::Color::White);

        leftEye.setPosition(sf::Vector2f(x + 7, y + 10));
        rightEye.setPosition(sf::Vector2f(x + 19, y + 10));

        window.draw(leftEye);
        window.draw(rightEye);

        // Draw dark pupils
        sf::CircleShape leftPupil(1.8f);
        sf::CircleShape rightPupil(1.8f);

        leftPupil.setFillColor(sf::Color::Black);
        rightPupil.setFillColor(sf::Color::Black);

        leftPupil.setPosition(sf::Vector2f(x + 9, y + 12));
        rightPupil.setPosition(sf::Vector2f(x + 21, y + 12));

        window.draw(leftPupil);
        window.draw(rightPupil);
    }
}
//bonus
void Ghost::buildDistanceMap(const Maze& maze, sf::Vector2i playerPos)
{
    // set every cell to 999
    for (int r = 0; r < 21; r++)
    {
        for (int c = 0; c < 19; c++)
        {
            distMap[r][c] = 999;
        }
    }

    // Set player's cell to 0 (playerPos.y = row, playerPos.x = col)
    if (playerPos.y >= 0 && playerPos.y < 21 && playerPos.x >= 0 && playerPos.x < 19)
    {
        distMap[playerPos.y][playerPos.x] = 0;
    }

    int dRow[] = { -1, 0, 1, 0 };
    int dCol[] = { 0, -1, 0, 1 };

    // 2 & 3. Repeat passes over open cells until a complete pass changes nothing
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int r = 0; r < 21; r++)
        {
            for (int c = 0; c < 19; c++)
            {
                // Walls never get a number
                if (maze.isWall(c, r))
                    continue;

                for (int d = 0; d < 4; d++)
                {
                    int nr = r + dRow[d];
                    int nc = c + dCol[d];

                    if (nr >= 0 && nr < 21 && nc >= 0 && nc < 19 && !maze.isWall(nc, nr))
                    {
                        if (distMap[nr][nc] + 1 < distMap[r][c])
                        {
                            distMap[r][c] = distMap[nr][nc] + 1;
                            changed = true;
                        }
                    }
                }
            }
        }
    }
}

void Ghost::toggleDistanceMap()
{
    showDistanceMap = !showDistanceMap;
}

void Ghost::drawDistanceMap(sf::RenderWindow& window, const sf::Font& font) const
{
    if (!showDistanceMap)
        return;

    sf::Text numText(font);
    numText.setCharacterSize(11);
    numText.setFillColor(sf::Color(180, 255, 180));

    for (int r = 0; r < 21; r++)
    {
        for (int c = 0; c < 19; c++)
        {
            // Only draw numbers on reachable open cells (walls stay 999)
            if (distMap[r][c] < 999)
            {
                numText.setString(std::to_string(distMap[r][c]));
                // +50.0f matches your top HUD vertical offset
                numText.setPosition(sf::Vector2f(c * tileSize + 8.0f, r * tileSize + 58.0f));
                window.draw(numText);
            }
        }
    }
}