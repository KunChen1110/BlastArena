<div align="center">

# BlastArena

### Bomberman-inspired arcade game built in C++ with SDL2

[English](README.md) | [简体中文](README.zh-CN.md)


<p>
  <img src="https://img.shields.io/badge/C++-11-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++ 11">
  <img src="https://img.shields.io/badge/SDL2-Game_Framework-173F5F?style=flat-square" alt="SDL2">
  <img src="https://img.shields.io/badge/CMake-Build-064F8C?style=flat-square&logo=cmake&logoColor=white" alt="CMake">
  <img src="https://img.shields.io/badge/Visual_Studio-Win32-5C2D91?style=flat-square&logo=visualstudio&logoColor=white" alt="Visual Studio Win32">
</p>

<br>

<img src="image/gameOverView.png" alt="BlastArena overview screen" width="760">

<p><em>Main overview screen for the BlastArena arcade game.</em></p>

</div>

---

## Overview

**BlastArena** is a Bomberman-inspired desktop arcade game implemented in C++ on top of SDL2. The player navigates a grid-based arena, places bombs, breaks obstacles, collects power-ups, and defeats enemies before losing all health.

The project includes a complete game loop, menu flow, mode selection, pause screen, save/load support, high score persistence, animated sprites, custom tile rendering, bomb blast propagation, and several enemy behaviours.

---

## Features

| Feature | Description |
| --- | --- |
| **Tile-Based Arena** | Grid map with walls, stones, fences, switches, doors, power-up tiles, and walkable paths |
| **Bomb System** | Bomb placement, timed detonation, directional blast propagation, obstacle interaction, and enemy damage |
| **Enemy AI** | Random enemies, chaser enemies, and predictive enemies with different movement behaviours |
| **Game Modes** | Easy, Hard, and Extreme Fog modes with different rules and difficulty tuning |
| **Extreme Fog** | Limited visibility around the player, with fog radius changes during gameplay |
| **Power-Ups** | Extra bomb capacity, movement speed boost, and stronger explosion range |
| **Save / Resume** | Save an active run and continue from the main menu |
| **High Scores** | Persistent high score table with name entry after victory |
| **Custom UI Assets** | Pixel-art menu screens, HUD icons, sprites, tiles, explosions, win screen, lose screen, and pause overlay |

---

## Preview

### Mode Selection

Choose between Easy, Hard, and Extreme Fog before starting a run.

<div align="center">
  <img src="image/modeSelection.png" alt="Mode selection screen" width="820">
  <br>
  <em>Figure 1 - Mode selection screen</em>
</div>

### Gameplay

The main game screen combines the tile arena, player and enemy sprites, bomb placement, HUD state, and power-up collection.

<div align="center">
  <img src="image/gamePlay.png" alt="Main gameplay screen" width="820">
  <br>
  <em>Figure 2 - Standard gameplay view</em>
</div>

### Extreme Fog Mode

Extreme Fog restricts visibility and makes navigation more tactical. The player must track nearby tiles, enemy movement, and explosion danger with reduced information.

<div align="center">
  <img src="image/fogMode.png" alt="Extreme fog mode gameplay" width="820">
  <br>
  <em>Figure 3 - Extreme Fog mode</em>
</div>

---

## Controls

| Action | Input |
| --- | --- |
| Move player | Arrow keys |
| Place bomb | `Space` |
| Pause game | `Esc` |
| Save current run | `S` while playing |
| Start from menu | `Enter` |
| Load saved game | `L` from menu |
| Open help screen | `H` from menu |
| Select mode | `1`, `2`, `3`, or mouse |
| Return to menu | `Esc` or on-screen buttons |

---

## How It Works

The game is structured around a small SDL framework and a state-driven game layer. `Scykc5Engine` owns the active state and routes input, rendering, object setup, and transitions. Gameplay-specific logic lives mainly inside `PlayingState`, while enemies, bombs, power-ups, tiles, and save data are represented by focused classes.

```mermaid
flowchart LR
    Menu["MenuState"] --> Mode["ModeSelectionState"]
    Mode --> Play["PlayingState"]
    Play --> Pause["PausedState"]
    Pause --> Play
    Play --> Win["WinState"]
    Play --> Lose["LoseState"]
    Win --> Scores["HighScoreState"]
    Lose --> Menu
    Scores --> Menu
```

| Component | Responsibility |
| --- | --- |
| `Scykc5Engine` | Main game engine, state transitions, score tracking, and high-level event routing |
| `PlayingState` | Active level state, object setup, bombs, enemies, fog, saving, collisions, win/loss checks |
| `Scykc5TileManager` | Tile map values, tile rendering, blocking logic, and power-up tile handling |
| `Player` | Player movement, animation, collision, health, bomb capacity, and power-up effects |
| `Enemy` classes | Shared enemy behaviour plus random, chaser, and predictive variants |
| `SaveManager` | Save file, level snapshot, game snapshot, and high score persistence |

---

## Build Requirements

Install the following dependencies:

- CMake 3.10 or newer
- C++ compiler with C++11 support
- SDL2
- SDL2_image
- SDL2_ttf

macOS with Homebrew:

```sh
brew install cmake sdl2 sdl2_image sdl2_ttf
```

Ubuntu/Debian:

```sh
sudo apt install cmake g++ libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

---

## Build And Run

```sh
cmake -S . -B build
cmake --build build
./build/BlastArena
```

The CMake build copies `CourseworkBase/resources` into the build directory so the executable can load fonts, sprites, tiles, and UI images at runtime.

---

## Windows

This repository also keeps a Visual Studio solution with bundled Win32 SDL files.

1. Open `CourseworkBase.sln`.
2. Build the `BlastArena` project.
3. Run the generated executable from Visual Studio or the output directory.

The Visual Studio project uses:

- `SDL/include`
- `SDL/libx86`
- `SDL/SDL2_dlls_x86`

---

## Project Structure

```text
CourseworkBase/
  include/framework/   SDL framework support code
  include/game/core/   game modes, state interface, engine, save manager, shared logic
  include/game/entities/
                       player, enemies, bombs, explosions, and power-ups
  include/game/rendering/
                       sprite, image, and pixel mapping helpers
  include/game/states/ menu, gameplay, pause, win, lose, help, and high-score states
  include/game/tiles/  tile map rendering and collision values
  src/framework/       SDL framework implementation
  src/game/            BlastArena game implementation, grouped like include/game
  resources/           sprites, tiles, UI art, font, and runtime save folder

image/                 README screenshots
cmake/                 SDL discovery modules for CMake
SDL/                   bundled Win32 SDL headers, libraries, and DLLs
```
