# Zombie Survival

A 2D zombie survival game built with **C++** and **raylib**. The player fights incoming zombies, manages ammunition, survives as long as possible, and tries to achieve a high score.

## Features

- **Login and registration** using a username and password.
- **Player movement and aiming** with mouse-based direction.
- **Zombie enemies** with different types:
  - Weak Zombie
  - Strong Zombie
- **Enemy AI** that follows the player.
- **Obstacle collision** for the player and enemies.
- **Combat system** with bullets and zombie health.
- **Weapon and ammunition system**, including magazine ammo, reserve ammo, and reloading.
- **Player health** and a Game Over screen.
- **Score system** that awards points when a zombie is defeated.
- **Leaderboard** that displays the top 10 scores.
- **Play Again** option to restart the game.

## Technologies Used

- C++
- raylib
- Object-Oriented Programming (OOP)
- File handling for user accounts and high scores

## Requirements

To build and run the project, you need:

- A C++ compiler with C++17 support (or a compatible version).
- raylib installed in the project.
- Windows with the required raylib libraries.

The build command below assumes the project has this layout:

```text
ZombieSurvival/
├── main.cpp
├── include/
├── src/
└── raylib/
    ├── include/
    └── lib/
```

## Build on Windows

Open PowerShell or a terminal in the project root directory and run:

```bash
g++ main.cpp src/Game.cpp src/Player.cpp src/Person.cpp src/Map.cpp src/Weapon.cpp src/Ammo.cpp src/Bullet.cpp src/Enemy.cpp src/Zombie.cpp src/WeakZombie.cpp src/StrongZombie.cpp -Iinclude -Iraylib/include -Lraylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -o game.exe
```

Then run:

```powershell
.\game.exe
```

Make sure the raylib header files are inside `raylib/include` and the raylib library is inside `raylib/lib`. If your raylib installation is in a different location, update the include and library paths in the build command.

## Controls

| Action | Control |
|---|---|
| Move player | `W`, `A`, `S`, `D` |
| Aim | Move the mouse |
| Fire weapon | Hold left mouse button |
| Reload | `R` |

## Data Files

The game uses local text files for storing data:

- `users.txt` — registered usernames and passwords.
- `highscores.txt` — saved usernames and high scores.

These files are created/read relative to the game's working directory. Keep them in the directory from which you run the game.

> **Security note:** This project is a learning/demo project. The current local text-file account system should not be used for real user credentials because passwords are not securely hashed.

## Project Structure

The project is organized around classes that separate game responsibilities. Main classes include:

- `Game` — controls the main game loop, updates, collisions, score, and game states.
- `Person` — shared base class for characters.
- `Player` — handles player movement, health, and aiming.
- `Enemy` — provides common enemy movement, collision, health, and attack behavior.
- `Zombie`, `WeakZombie`, `StrongZombie` — zombie enemy types.
- `Weapon`, `Ammo`, `Bullet` — weapon, ammunition, and projectile systems.
- `Map` — draws the game map and provides obstacles.
- `LoginScreen` — login and registration interface.
- `GameOverScreen` — displays the final score and game-over actions.
- `LeaderBoard` — loads, sorts, saves, and displays high scores.

## Notes

- The game uses a frame-based update loop with `GetFrameTime()` for delta-time movement.
- Zombie movement is calculated toward the player's position and checked against map obstacles.
- The leaderboard is loaded from `highscores.txt` when the game ends or the leaderboard screen is opened.

## Future Improvements

Possible improvements include:

- Secure password hashing.
- More enemy types and difficulty levels.
- Additional weapons and maps.
- Improved sound effects and background music.
- More polished menus and gameplay balancing.

## Author

Add your name and contact links here.
