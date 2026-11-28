# Tetris (PF Semester Project)

A Tetris game in C++ with SFML 3.0.2, built for the Programming Fundamentals semester project at FAST.

## Team

| Name | Roll Number |
|------|-------------|
| Rana Muhammad Ashir | 26L-0858 |
| Fahad Zia | 26L-0546 |
| Muhammad Safwan Sarfaraz | 26L-0508 |

## Features

- Pieces loaded from `pieces.txt`, with 7 shapes and colours
- Move, rotate, soft drop and hard drop, with collision checks
- Falling and locking, with the next piece chosen at random
- Shadow piece showing where the falling piece will land
- Hold box: press C to store a piece and swap it back (once per piece)
- Line clearing with scoring, and a level up every 10 lines
- Speed increases with each level
- Side panel showing score, lines, level, the next piece and the held piece
- Main menu: New Game, Continue, Exit
- Game over screen with the final score
- Save and continue: Esc saves the game to `savegame.txt`

## Controls

| Key | Action |
|-----|--------|
| Left / A | Move left |
| Right / D | Move right |
| Down / S | Move down |
| Up / W | Rotate clockwise |
| Space | Hard drop |
| C | Hold piece (once per piece) |
| Enter | Select in menu / leave game over screen |
| Esc | Save and go to menu |

## How to run

1. Install Visual Studio and set up SFML 3.0.2 (C++17).
2. Open the project in `PF-Project` and make sure `pieces.txt` and `arial.ttf` are in the same folder as `main.cpp`.
3. Build and run with Ctrl + F5.

## Screenshots

**Gameplay**

![Gameplay](PF-Project/gameplay.png)

**Game over**

![Game over](PF-Project/game_over.png)