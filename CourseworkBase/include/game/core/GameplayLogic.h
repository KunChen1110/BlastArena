#pragma once

#include <string>
#include <vector>
#include "GameOutcome.h"

struct GridPos
{
    int x;
    int y;

    bool operator==(const GridPos& other) const
    {
        return x == other.x && y == other.y;
    }
};

struct PixelRect
{
    float x;
    float y;
    float w;
    float h;
};

struct MovementBias
{
    int x;
    int y;
};

namespace GameplayLogic
{
    GridPos nearestTileForCentre(
        float centreX,
        float centreY,
        int roomLeft,
        int roomTop,
        int tileSize,
        int cols,
        int rows,
        MovementBias bias = {0, 0});

    GridPos tileTopLeft(
        int tileX,
        int tileY,
        int roomLeft,
        int roomTop,
        int tileSize);

    std::vector<GridPos> occupiedTiles(
        const PixelRect& rect,
        int roomLeft,
        int roomTop,
        int tileSize,
        int cols,
        int rows);

    bool blastHitsRect(
        const std::vector<GridPos>& blastTiles,
        const PixelRect& rect,
        int roomLeft,
        int roomTop,
        int tileSize,
        int cols,
        int rows);

    PixelRect insetRect(const PixelRect& rect, float inset);
    PixelRect actorFootCollisionRect(const PixelRect& drawRect);
    bool rectsOverlap(const PixelRect& a, const PixelRect& b);
    bool alphaMasksOverlap(
        const std::vector<unsigned char>& a,
        int aWidth,
        int aHeight,
        const std::vector<unsigned char>& b,
        int bWidth,
        int bHeight);

    int manhattanDistance(GridPos a, GridPos b);
    bool shouldHoldPosition(int currentTime, int holdUntilTime, bool inDanger, bool moving);
    bool levelRowsHaveWidth(const std::vector<std::string>& rows, int width);
    int countLevelTiles(const std::vector<std::string>& rows, char tile);
    bool spawnZoneIsClear(
        const std::vector<std::string>& rows,
        GridPos spawn,
        const std::vector<GridPos>& requiredOffsets);

    std::string formatClock(int totalSeconds);
    int visibleHeartCount(int currentHp, int maxHp);
    int healthAfterDamage(int currentHp, int damage);
    LoseCause loseCauseForBombOwner(BombOwner owner);
    bool shouldDrawDuringHitFlash(int currentTime, int flashUntilTime, int flashIntervalMs);
    int timeScoreForVictory(int elapsedSeconds);
    int victoryScore(
        int elapsedSeconds,
        int playerHealth,
        int maxHealth,
        int cratesDestroyed,
        int enemiesDefeated);
}
