# 2D Space Shooter

A classic arcade-style 2D space shooter game written in **C++** using **OpenGL** and **GLUT (FreeGLUT)**. Pilot your spaceship, dodge asteroids, blast enemy ships, and take down a multi-phase boss.

---

## Gameplay

You control a spaceship at the bottom of the screen against a dynamic, animated space background (twinkling stars, a pulsing nebula, and occasional shooting stars). Your goal is to survive as long as possible, rack up points, and defeat the boss.

### Enemies & Hazards

| Entity | Behavior | Points |
|---|---|---|
| **Asteroid** | Spawns from the top, falls down at varying speeds. | +5 |
| **Regular Enemy Ship** | Strafes left/right, fires straight red bullets. | +10 |
| **Advanced Enemy Ship** | Appears after score ≥ 100. Fires a 3-bullet electric blue spread (curving side bullets). | +25 |
| **Boss** | Activates at the start (score ≥ 0). Has 15 HP, multiple phases, radial shots and beam attacks. | bonus on defeat |

### Player Stats

- **Lives:** 3 (lose one per collision/hit, game over at 0)
- **Score:** Persistent across the run, displayed top-left
- **Window:** 800 × 600

---

## Controls

| Key | Action |
|---|---|
| `A` | Move left |
| `D` | Move right |
| `Space` | Fire bullet |

The player only moves horizontally. Bullets travel straight up.

---

## Project Structure

```
space-shooter-master/
├── main.cpp                      # Game entry point, main loop, player, collisions
├── game_logic.cpp / .h           # Score, lives, game-over state, text rendering
├── asteroid.h                    # Procedural asteroid drawing (with craters)
├── asteroid_explosion.cpp / .h   # Standard explosion animation
├── advanced_enemy_explosion.cpp/.h  # Star-shaped explosion for advanced enemies
├── enemy_spaceship.cpp / .h      # Enemy ship logic, bullets, electro-spread
├── boss.cpp / .h                 # Boss class with phases, attacks, health bar
├── space_background.h            # Animated stars, nebula, shooting stars
├── stb_image.h                   # Single-header image loader (PNG textures)
├── resource.h / resource1.h      # Resource headers (Visual Studio)
├── Project2.sln                  # Visual Studio solution
├── Project2.vcxproj              # Visual Studio project file
└── assets/
    ├── player_spaceship.png
    ├── enemy_spaceship.png
    ├── Advanced_enemy.png
    └── boss.png
```

---

## Requirements

- **C++ compiler** with C++11 or later (MSVC, g++, or clang)
- **OpenGL** (`opengl32`, `glu32`)
- **FreeGLUT** (or any GLUT implementation)
- **stb_image.h** — already included in the project

---

## How to Build & Run

### Option 1 — Windows (Visual Studio, recommended)

The project ships with a Visual Studio solution (`Project2.sln`) targeting **Platform Toolset v143** (Visual Studio 2022).

1. Install **Visual Studio 2022** with the *Desktop development with C++* workload.
2. Install **FreeGLUT** for your platform (e.g., via `vcpkg install freeglut:x86-windows` or by downloading prebuilt binaries and pointing the project to the include/lib folders).
3. Open `Project2.sln` in Visual Studio.
4. Make sure the linker includes: `opengl32.lib`, `glu32.lib`, `freeglut.lib` (already configured for `opengl32.lib` and `glu32.lib` in the project file — you may need to add `freeglut.lib`).
5. Set the **working directory** to the project folder so the `assets/` images load correctly (Project → Properties → Debugging → Working Directory = `$(ProjectDir)`).
6. Build and run with **F5** (Debug) or **Ctrl+F5** (Release).

### Option 2 — Linux (g++ + FreeGLUT)

1. Install dependencies (Debian/Ubuntu):
   ```bash
   sudo apt-get install build-essential freeglut3-dev libglu1-mesa-dev
   ```
2. From the project root, compile:
   ```bash
   g++ -std=c++11 main.cpp game_logic.cpp asteroid_explosion.cpp \
       enemy_spaceship.cpp boss.cpp advanced_enemy_explosion.cpp \
       -lGL -lGLU -lglut -o space_shooter
   ```
   *Note:* the project uses `sprintf_s` (a Microsoft-specific function) in `main.cpp`. On Linux/macOS, replace it with `snprintf` before compiling, e.g.:
   ```cpp
   snprintf(buffer, sizeof(buffer), "Score: %d", getScore());
   ```
   Also, rename `assets/Advanced_enemy.png` to `assets/advanced_enemy.png` to match the lowercase reference in `main.cpp` (case-sensitive filesystem).
3. Run:
   ```bash
   ./space_shooter
   ```

### Option 3 — macOS

GLUT is deprecated but still works:
```bash
clang++ -std=c++11 main.cpp game_logic.cpp asteroid_explosion.cpp \
    enemy_spaceship.cpp boss.cpp advanced_enemy_explosion.cpp \
    -framework OpenGL -framework GLUT -Wno-deprecated-declarations \
    -o space_shooter
./space_shooter
```
Apply the same `sprintf_s` → `snprintf` and filename-case fixes as above.

---

## Important Notes & Caveats

- **Asset paths are relative.** The game looks for `assets/player_spaceship.png`, `assets/enemy_spaceship.png`, `assets/advanced_enemy.png`, and `assets/boss.png` relative to the working directory. Make sure you run the executable from the project root (or set the working directory accordingly in your IDE).
- **`stb_image.h` is included once** with `#define STB_IMAGE_IMPLEMENTATION` inside `enemy_spaceship.cpp`. Do not redefine this elsewhere or you'll get linker errors.
- **`game_logic.cpp` initializes `lives` to a huge placeholder value**, but `resetGame()` is called at startup and resets it to `3`. The game starts with 3 lives.
- **No restart screen** — when you run out of lives, the game prints `Game Over! Final Score: N` to the console and exits.

---

## How the Game Loop Works

1. `glutTimerFunc` calls `update()` every 16 ms (~60 FPS).
2. Each frame:
   - Stars, bullets, asteroids, enemies, explosions, and the boss are updated.
   - New asteroids/enemies spawn randomly based on score thresholds.
   - Collisions are checked between player↔asteroids, bullets↔asteroids, bullets↔enemies, enemy bullets↔player, and bullets↔boss.
   - The screen is redrawn via `display()`.
3. The boss activates immediately and goes through health-based attack phases (radial shots, multi-direction beams).

---

## Credits

- **stb_image** by Sean Barrett — public domain image loader.
- Built with OpenGL + GLUT.

Enjoy blasting space rocks! 🚀
