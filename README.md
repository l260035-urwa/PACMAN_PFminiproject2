# Pac-Man (Programming Fundamentals Mini-Project)

A classic 2D arcade Pac-Man game built in C++ using the **SFML 3** graphics library. The player navigates a grid-based maze loaded from an external text file, collects pellets and power pellets, avoids four distinct ghosts, and aims to clear the board before running out of lives.

## Team Members & Contributions

| Name | Roll Number | GitHub Username | Assigned Features |
| :--- | :--- | :--- | :--- |
| Urwa Baig | [Your Roll No] | [Your GitHub] | Feature 5 (Ghost AI & Collisions), Feature 6 (HUD, Win/Loss & Restart), Feature 9 (Documentation) |
| Kashaf-Ul-Iman | [Roll No] | Kashaf-Ul-Iman | [Features 1–4 / Assigned Parts] |
| [Member 3 Name] | [Roll No] | [GitHub Username] | [Assigned Parts] |

## Features Implemented

1. **Game Window & Loop (Feature 1):** Configured a `570 x 680` SFML window running at 60 FPS with event polling and frame updates.
2. **File-Based Maze Loading (Feature 2):** Dynamically loads the `21 x 19` grid layout from `maze.txt`, rendering walls (`#`), regular pellets (`.`), power pellets (`O`), and spawn positions (`P` and `G`).
3. **Player Movement & Wall Collision (Feature 3):** Smooth grid-aligned movement for Pac-Man with pre-turn wall checking so the player never clips through walls.
4. **Pellet Collection & Scoring (Feature 4):** Eating regular pellets awards **10 points** and eating power pellets awards **50 points** while triggering frightened mode.
5. **Ghost AI & Frightened Mode (Feature 5):** Implemented four ghosts using parallel arrays. Ghosts `0` and `2` act as chasers using Manhattan distance with strict tie-breaking (`Up, Left, Down, Right`), while Ghosts `1` and `3` wander randomly without reversing at intersections. Power pellets turn all ghosts blue for **5 seconds** at reduced speed, allowing Pac-Man to eat them for **200 points** each. Both same-cell and cell-swap collisions are detected.
6. **Lives, HUD & End-Game Screens (Feature 6):** Displays real-time **Score** and **Lives** (starting at 3) in the bottom HUD strip, freezes gameplay upon **You Win** or **Game Over**, and supports instant game reset.

## Controls

| Key | Action |
| :--- | :--- |
| **W / Up Arrow** | Move Up |
| **S / Down Arrow** | Move Down |
| **A / Left Arrow** | Move Left |
| **D / Right Arrow** | Move Right |
| **R** | Restart game after Win or Game Over |
| **Esc** | Exit the game |

## Project Structure

1. `main.cpp` manages the main SFML window, input handling, game loop, HUD text, and end-game overlays.
2. `Maze.h` and `Maze.cpp` handle loading `maze.txt`, validating characters, rendering tiles, and tracking remaining pellets.
3. `Player.h` and `Player.cpp` manage Pac-Man's grid position, direction changes, wall checks, and rendering.
4. `Ghost.h` and `Ghost.cpp` control the four ghosts' parallel arrays, chaser and wanderer AI, frightened timer, collision checks, and rendering.
5. `maze.txt` stores the `21 x 19` level map layout.

## How to Build and Run

1. **Prerequisites:** Install **Visual Studio 2022/2026** with the Desktop Development with C++ workload and **SFML 3.0+**.
2. **Clone the Repository:** Download or clone `PACMAN_PFminiproject2` to your local machine.
3. **Configure SFML Paths:** Open `PacMan.sln` in Visual Studio and ensure **C/C++ -> General -> Additional Include Directories** points to your SFML `include` folder and **Linker -> General -> Additional Library Directories** points to your SFML `lib` folder.
4. **Copy DLLs & Maze File:** Make sure `maze.txt` and the required SFML `.dll` files are present in the working/executable directory.
5. **Run:** Press `Ctrl + F5` in Visual Studio to build and launch the game.
6.
