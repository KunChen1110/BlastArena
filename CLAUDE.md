# CLAUDE.md — Bomb-it (COMP2006 CW2)

## Project Overview

A **Q版泡泡堂 (Cute Bomberman)** clone built on the professor's SDL2 framework for COMP2006 coursework Part 2. The game features grid-based movement, bomb placement with cross-shaped explosions, destructible walls, AI enemies, power-ups, and multiple game states.

**Goal: aim for full marks (80/80 on CW2).**

---

## Hard Constraints (from coursework spec)

1. **NEVER modify framework files** (`include/framework/`, `src/framework/`). Only subclass them.
2. **All code must be original** — do not copy demo code verbatim. Understand and rewrite with visible differences.
3. **No external libraries** beyond what the framework already uses (SDL2, SDL_image, etc.).
4. **Must compile and run without crashes.** Crashes = percentage mark penalties (10%-40%). Memory leaks on exit = -10%.
5. **Demo video (up to 6 minutes)** + documentation file required for submission.
6. Engine class naming: `Scykc5Engine` (capitalised username + "Engine").
7. TileManager naming: `Scykc5TileManager` (username + "TileManager").

---

## Build & Run

macOS (current dev platform):
```bash
cd CourseworkBase
make        # or use the Makefile / CMake setup
./output    # run the game
```

Also targets Windows (MSVC / Visual Studio via `.vcxproj`).

---

## Architecture

```
CourseworkBase/
  include/framework/    # DO NOT TOUCH — BaseEngine, DisplayableObject, TileManager, etc.
  include/demos/        # Our game headers
  src/demos/            # Our game source
  resources/            # Sprites & images (35x35 tile size)

Key classes (all in src/demos/ and include/demos/):

Engine & States:
  Scykc5Engine          # Main engine (subclass of BaseEngine), owns state machine
  GameState (abstract)  # State pattern base — virtDraw/virtUpdate/virtKeyDown etc.
    MenuState           # Start screen with mode selection
    PlayingState        # Core gameplay loop
    PausedState         # Pause overlay
    WinState            # Victory screen
    LoseState           # Defeat screen
    NameEntryState      # High-score name input

Game Objects (all subclass DisplayableObject):
  Player                # Keyboard-controlled (arrows + mouse click to place bomb)
  Bomb                  # Timed fuse → cross explosion, chain reactions
  Explosion             # Animated explosion effect
  PowerUp               # Dropped by destroyed walls (speed, extra bombs)
  Enemy (intermediate)  # Adds HP, grid movement, death logic
    RandomEnemy         # Wanders randomly
    ChaserEnemy         # Chases player (BFS pathfinding)
    PredictorEnemy      # Predicts player path (advanced AI)

Tile & Map:
  Scykc5TileManager     # Game map with tile types
  Scykc5TileManagerV2   # Alternative/enhanced tile manager

Utilities:
  SaveManager           # Save/load game state to file
  AnimationStrip<N>     # Template class for sprite animation
  SpriteSheet           # Sprite sheet loading
```

### Tile Types
| Value | Meaning        |
|-------|----------------|
| 0     | Grass (empty)  |
| 1     | Wall (indestructible) |
| 2     | Earth/brick (destructible) |
| 3     | Fence/barrier  |
| 4     | Power-up: speed |
| 5     | Power-up: bomb  |

Grid: 36 columns x 20 rows, TILE_SIZE = 35 pixels.

---

## CW2 Marking Criteria Checklist (80 marks total)

### 1. Program States (max 6, 2 advanced)
- **2 marks:** Start-up, pause, running states that differ in appearance AND behaviour
- **2 marks:** 5+ states, including win/lose, correct reset back to start
- **2 marks (adv):** State Pattern via subtype polymorphism (GameState base + subclasses), NOT if/switch

### 2. Save/Load (max 6, 2 advanced)
- **2 marks:** Save and load at least one value to/from file
- **2 marks:** Load structured data (map, positions), visibly changes something
- **2 marks (adv):** Full game state save/reload — all objects, tiles, positions, resume from where left off

### 3. Displayable Object Sub-classing (max 2)
- **2 marks:** 3+ displayable classes, different appearance/behaviour, intermediate class with non-trivial behaviour (Enemy is our intermediate class between DisplayableObject and the 3 enemy types)

### 4. Create/Destroy Objects During State (max 4)
- **2 marks:** Dynamically add/remove objects after state starts (bombs appear/disappear, enemies die)
- **2 marks:** Properly add to/remove from DisplayableObjectContainer, call drawableObjectsChanged(), correct deletion timing

### 5. Complex AI (max 9, 3 advanced)
- **2 marks:** AI that changes behaviour by situation (e.g. chase if near, wander if far)
- **2 marks:** Good implementation with multiple decision-making (BFS pathfinding, intercept)
- **2 marks (adv):** Complex algorithm — shortest path, player prediction, impressive intelligence
- **3 marks (adv):** Exceptional implementation — complexity + elegance of C++

### 6. Pixel-Perfect Collision (max 4, 2 advanced)
- **2 marks:** Collision beyond rectangles/ovals — convex polygon or pixel-checking
- **2 marks (adv):** Works on arbitrarily complex irregular/concave shapes

### 7. Scrolling Background (max 2)
- **2 marks:** Background larger than window, smooth scrolling via copyAllBackgroundBuffer manipulation

### 8. Animated Background (max 2)
- **2 marks:** 5+ drawing surfaces, switch between them to animate background

### 9. Foreground Scrolling & Zooming (max 4, 2 advanced)
- **2 marks:** User scrolls foreground view (keys/mouse), all 4 directions
- **2 marks (adv):** Both scroll AND zoom using FilterPoints subclass

### 10. Animate Moving Objects (max 5, 3 advanced)
- **2 marks:** At least one object with changing appearance over time
- **3 marks (adv):** Smooth, visually impressive animation on objects

### 11. ImagePixelMapping (max 2)
- **2 marks:** Custom ImagePixelMapping subclass, used differently from demos

### 12. Tile Manager Usage (max 4, 2 advanced)
- **2 marks:** TileManager with 5+ tile types using images, multiple displayable objects
- **2 marks (adv):** Impressive usage — moving onto tiles triggers remote tile changes

### 13. Text Input (max 2)
- **2 marks:** Capture keyboard letters + DELETE, display typed text on screen (e.g. high-score name entry)

### 14. Templates / Operator Overloading / Smart Pointers (max 2)
- **2 marks:** Use at least one of these in a non-trivial, useful way (AnimationStrip<N> template covers this)

### 15. Additional Complexity (max 6, advanced)
- Up to **6 marks:** Impressive C++ features not covered by other criteria

### 16. Overall Impact/WOW Factor (max 20, all advanced)
- **5 marks:** Effort beyond minimum, good graphics, 3+ moving objects, 2+ states, smooth
- **5 marks:** Very impressive, fun, 2+ difficulty levels, complex tasks
- **10 marks:** "Would pay money for this" level quality — app-store comparable

---

## Game Design (Q版泡泡堂 / Cute Bomberman Style)

### Reference Implementation
A near-identical concept exists at `/Users/kun/Desktop/CPP资源/oop-finaltest/` (Cocos2d-x engine). Our game shares the same design goals but uses the professor's SDL2 framework. Key features to draw from:

### Core Gameplay
- **Grid-based map** with indestructible walls, destructible bricks, and open grass
- **Player** places bombs on grid tiles; bombs explode after ~2s fuse in a cross pattern
- **Explosions** destroy bricks, kill enemies, can chain-react with other bombs
- **Power-ups** drop from destroyed bricks: speed boost, extra bomb capacity, blast range increase
- **Enemies** with varying AI difficulty:
  - RandomEnemy: wanders aimlessly
  - ChaserEnemy: BFS pathfinding toward player
  - PredictorEnemy: anticipates player movement, plans traps

### Game Flow
1. **Menu** → select mode (single player vs AI / local 2-player)
2. **Playing** → clear enemies or outlast opponent; collect power-ups
3. **Pause** → resume or quit
4. **Win/Lose** → show result, option to play again or enter name for high score
5. **NameEntry** → keyboard text input for high score table

### Visual Style
- Q版 (cute/chibi) Bomberman aesthetic
- 35x35 pixel sprites for all game objects
- Animated walking (4-frame strips), bomb ticking (3 frames), explosion (multi-frame)
- Distinct visual themes per tile type

### Planned Features Mapped to Marks
| Feature | Covers Criteria |
|---------|----------------|
| State pattern (6 states) | #1 (6/6) |
| SaveManager (full state) | #2 (6/6) |
| Enemy hierarchy (3 types + intermediate) | #3 (2/2) |
| Bombs/explosions/powerups spawn & despawn | #4 (4/4) |
| PredictorEnemy with BFS + prediction | #5 (9/9) |
| Pixel-perfect collision via image overlap | #6 (4/4) |
| Large map with scrolling camera | #7 (2/2) |
| Animated background surfaces | #8 (2/2) |
| FilterPoints scroll + zoom | #9 (4/4) |
| AnimationStrip walk/explode animations | #10 (5/5) |
| Custom ImagePixelMapping | #11 (2/2) |
| Rich tile map with 5+ types + interactions | #12 (4/4) |
| NameEntryState keyboard input | #13 (2/2) |
| AnimationStrip<N> template | #14 (2/2) |
| Chain explosions, fog of war, etc. | #15 (6/6) |
| Polish, fun gameplay, impressive demo | #16 (20/20) |

---

## Development Guidelines

- Always test that the game **compiles and runs without crashes** before committing
- Prefer **new files/classes** over modifying existing ones when adding features
- Keep sprite fallbacks — if a PNG is missing, draw a coloured primitive instead
- Enemy and Player share grid movement logic; keep coordinate conversion consistent (`pixelToTile`, `tileToPixel`)
- Use `drawableObjectsChanged()` whenever adding/removing from the object container
- Delete objects at safe timing (end of update cycle, not during iteration)
- Save/load must handle ALL game state: player position, HP, bombs, enemies, tiles, score
