# AI logic notes

This file records the intent behind the enemy AI rules so changes are traceable
and easy to test during play.

## Reference pattern

The implementation is inspired by the structure in `mrboom-libretro`, especially:

- `ai/BotTree.cpp`: selector-style priority order:
  bonus target, bomb target, drop bomb, safe target.
- `ai/GridFunctions.cpp`: grid-derived decisions:
  flame/danger grids, travel cost grids, and best bomb cell scoring.

We do not copy the implementation. The local code keeps the current coursework
classes and maps the same ideas into simpler rules.

## Current local mapping

1. Danger has priority over everything.
   If an enemy is in a blast zone, it calls `findSafeTile()` before attacking or
   chasing. This mirrors mrboom's use of danger/flame grids before normal travel.

2. Bomb placement starts a tactical hold window.
   After dropping a bomb, the enemy retreats if possible. Once safe, it may wait
   until the bomb has exploded instead of immediately chasing back into the same
   corridor. If it becomes dangerous again, dodge still overrides the hold.

3. Enemy roles are intentionally different.
   `RandomEnemy` only chases when close; otherwise it wanders and acts as map
   pressure. `ChaserEnemy` directly follows the player by BFS. `PredictorEnemy`
   targets projected side cells to create an intercept/flank pattern.

4. Enemies can move toward bombable walls.
   If no direct path exists, an enemy should not pace in a small open pocket.
   It searches reachable cells for the nearest position adjacent to a fence,
   moves there, and bombs the fence if it has a safe escape.

5. Maps still matter.
   Bomberman AI reads better on maps with many destructible blocks and short
   corridors. Open maps make all shortest-path enemies eventually form a train,
   even with different personalities.

6. The default map is intentionally dense.
   `PlayingState::LEVEL` uses fixed stone pillars plus many destructible fences.
   Each spawn has a small clear zone, but most routes require bombing through
   blocks. This makes path choice, bomb timing, and enemy role differences more
   visible than an open arena.

## Validation checklist

- Place a bomb near an enemy: it should dodge, then be allowed to stop safely
  until the explosion ends.
- Run around the map for 20-30 seconds: `RandomEnemy` should not always join the
  direct chase line unless the player is near.
- Move in a straight corridor: `ChaserEnemy` should take the direct route, while
  `PredictorEnemy` should often prefer side/intercept cells when available.
- On an open map, some convergence is expected. On a denser map, the enemies
  should split more naturally because reachable target cells differ.
- On the default dense map, check that the player at `(1,1)` and enemies at
  `(16,1)`, `(1,8)`, and `(16,8)` can all move at the start.
