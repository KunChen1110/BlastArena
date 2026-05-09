#include "header.h"
#include "GameplayLogic.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace
{
    static int clampInt(int value, int minValue, int maxValue)
    {
        return std::max(minValue, std::min(maxValue, value));
    }
}

GridPos GameplayLogic::nearestTileForCentre(
    float centreX,
    float centreY,
    int roomLeft,
    int roomTop,
    int tileSize,
    int cols,
    int rows,
    MovementBias bias)
{
    // Bias by a quarter tile toward movement direction so that bomb placement
    // and anchor detection favour the tile the player is heading into.
    float biasedX = centreX + (float)bias.x * ((float)tileSize * 0.25f);
    float biasedY = centreY + (float)bias.y * ((float)tileSize * 0.25f);

    int tileX = (int)std::floor((biasedX - (float)roomLeft) / (float)tileSize);
    int tileY = (int)std::floor((biasedY - (float)roomTop) / (float)tileSize);

    GridPos out;
    out.x = clampInt(tileX, 0, cols - 1);
    out.y = clampInt(tileY, 0, rows - 1);
    return out;
}

GridPos GameplayLogic::tileTopLeft(
    int tileX,
    int tileY,
    int roomLeft,
    int roomTop,
    int tileSize)
{
    GridPos out;
    out.x = roomLeft + tileX * tileSize;
    out.y = roomTop + tileY * tileSize;
    return out;
}

std::vector<GridPos> GameplayLogic::occupiedTiles(
    const PixelRect& rect,
    int roomLeft,
    int roomTop,
    int tileSize,
    int cols,
    int rows)
{
    std::vector<GridPos> out;

    for (int ty = 0; ty < rows; ++ty)
    {
        float tileTop = (float)roomTop + (float)(ty * tileSize);
        float tileBottom = tileTop + (float)tileSize;
        float overlapTop = std::max(rect.y, tileTop);
        float overlapBottom = std::min(rect.y + rect.h, tileBottom);
        if (overlapBottom <= overlapTop) continue;

        for (int tx = 0; tx < cols; ++tx)
        {
            float tileLeft = (float)roomLeft + (float)(tx * tileSize);
            float tileRight = tileLeft + (float)tileSize;
            float overlapLeft = std::max(rect.x, tileLeft);
            float overlapRight = std::min(rect.x + rect.w, tileRight);
            if (overlapRight <= overlapLeft) continue;

            GridPos pos;
            pos.x = tx;
            pos.y = ty;
            out.push_back(pos);
        }
    }

    return out;
}

bool GameplayLogic::blastHitsRect(
    const std::vector<GridPos>& blastTiles,
    const PixelRect& rect,
    int roomLeft,
    int roomTop,
    int tileSize,
    int cols,
    int rows)
{
    std::vector<GridPos> occupied = occupiedTiles(rect, roomLeft, roomTop, tileSize, cols, rows);
    for (std::size_t i = 0; i < blastTiles.size(); ++i)
    {
        for (std::size_t j = 0; j < occupied.size(); ++j)
        {
            if (blastTiles[i] == occupied[j])
                return true;
        }
    }
    return false;
}

PixelRect GameplayLogic::insetRect(const PixelRect& rect, float inset)
{
    if (inset < 0.0f)
        inset = 0.0f;

    float maxInsetX = rect.w * 0.5f;
    float maxInsetY = rect.h * 0.5f;
    float insetX = std::min(inset, maxInsetX);
    float insetY = std::min(inset, maxInsetY);

    PixelRect out;
    out.x = rect.x + insetX;
    out.y = rect.y + insetY;
    out.w = std::max(0.0f, rect.w - insetX * 2.0f);
    out.h = std::max(0.0f, rect.h - insetY * 2.0f);
    return out;
}

PixelRect GameplayLogic::actorFootCollisionRect(const PixelRect& drawRect)
{
    // Top-down sprites are taller than their floor footprint: hair and body
    // may overlap nearby blocks visually, but only the feet occupy the map.
    PixelRect out;
    out.x = drawRect.x + drawRect.w * 0.20f;
    out.y = drawRect.y + drawRect.h * (38.0f / 70.0f);
    out.w = drawRect.w * 0.60f;
    out.h = drawRect.h * (24.0f / 70.0f);
    return out;
}

bool GameplayLogic::rectsOverlap(const PixelRect& a, const PixelRect& b)
{
    return a.x < b.x + b.w &&
           a.x + a.w > b.x &&
           a.y < b.y + b.h &&
           a.y + a.h > b.y;
}

bool GameplayLogic::alphaMasksOverlap(
    const std::vector<unsigned char>& a,
    int aWidth,
    int aHeight,
    const std::vector<unsigned char>& b,
    int bWidth,
    int bHeight)
{
    if (aWidth <= 0 || aHeight <= 0 || bWidth <= 0 || bHeight <= 0)
        return false;
    if ((int)a.size() < aWidth * aHeight || (int)b.size() < bWidth * bHeight)
        return false;

    int w = std::min(aWidth, bWidth);
    int h = std::min(aHeight, bHeight);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            if (a[y * aWidth + x] > 0 && b[y * bWidth + x] > 0)
                return true;
    return false;
}

int GameplayLogic::manhattanDistance(GridPos a, GridPos b)
{
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

bool GameplayLogic::shouldHoldPosition(int currentTime, int holdUntilTime, bool inDanger, bool moving)
{
    return currentTime < holdUntilTime && !inDanger && !moving;
}

bool GameplayLogic::levelRowsHaveWidth(const std::vector<std::string>& rows, int width)
{
    for (std::size_t i = 0; i < rows.size(); ++i)
        if ((int)rows[i].size() != width)
            return false;
    return true;
}

int GameplayLogic::countLevelTiles(const std::vector<std::string>& rows, char tile)
{
    int count = 0;
    for (std::size_t y = 0; y < rows.size(); ++y)
        for (std::size_t x = 0; x < rows[y].size(); ++x)
            if (rows[y][x] == tile)
                ++count;
    return count;
}

bool GameplayLogic::spawnZoneIsClear(
    const std::vector<std::string>& rows,
    GridPos spawn,
    const std::vector<GridPos>& requiredOffsets)
{
    for (std::size_t i = 0; i < requiredOffsets.size(); ++i)
    {
        int x = spawn.x + requiredOffsets[i].x;
        int y = spawn.y + requiredOffsets[i].y;
        if (y < 0 || y >= (int)rows.size()) return false;
        if (x < 0 || x >= (int)rows[y].size()) return false;
        if (rows[y][x] != '.') return false;
    }
    return true;
}

std::string GameplayLogic::formatClock(int totalSeconds)
{
    if (totalSeconds < 0)
        totalSeconds = 0;

    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d", minutes, seconds);
    return std::string(buf);
}

int GameplayLogic::visibleHeartCount(int currentHp, int maxHp)
{
    if (maxHp < 0)
        maxHp = 0;
    return clampInt(currentHp, 0, maxHp);
}

int GameplayLogic::healthAfterDamage(int currentHp, int damage)
{
    if (damage < 0)
        damage = 0;
    return std::max(0, currentHp - damage);
}

LoseCause GameplayLogic::loseCauseForBombOwner(BombOwner owner)
{
    return owner == BombOwner::Enemy ? LoseCause::Enemy : LoseCause::Self;
}

bool GameplayLogic::shouldDrawDuringHitFlash(int currentTime, int flashUntilTime, int flashIntervalMs)
{
    if (currentTime >= flashUntilTime)
        return true;
    if (flashIntervalMs <= 0)
        return true;
    int interval = currentTime / flashIntervalMs;
    return (interval % 2) == 0;
}

int GameplayLogic::timeScoreForVictory(int elapsedSeconds)
{
    if (elapsedSeconds < 0)
        elapsedSeconds = 0;

    if (elapsedSeconds <= 60) return 1200;
    if (elapsedSeconds <= 120) return 900;
    if (elapsedSeconds <= 180) return 700;
    if (elapsedSeconds <= 240) return 500;
    if (elapsedSeconds <= 300) return 350;
    return 200;
}

int GameplayLogic::victoryScore(
    int elapsedSeconds,
    int playerHealth,
    int maxHealth,
    int cratesDestroyed,
    int enemiesDefeated)
{
    int health = std::min(visibleHeartCount(playerHealth, maxHealth), 3);
    int crates = std::max(0, cratesDestroyed);
    int enemies = std::max(0, enemiesDefeated);

    return timeScoreForVictory(elapsedSeconds)
        + health * 350
        + crates * 40
        + enemies * 500;
}
