#pragma once
#include "DisplayableObject.h"
#include "SpriteSheet.h"
#include "GameplayLogic.h"
#include <vector>
#include <utility>
#include <cmath>

class Scykc5Engine;
class Scykc5TileManager;
class Player;

// Lightweight bomb info for AI danger queries
struct BombInfo { int x, y, range, remainingMs, fuseMs; };

class Enemy : public DisplayableObject
{
public:
    Enemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
          int startTileX, int startTileY, float pixelSpeed);
    virtual ~Enemy();

    virtual void virtDoUpdate(int iCurrentTime) override = 0;
    void virtDraw() override;
    virtual unsigned int getColor() const { return 0x808080; }

    int  getTileX() const { return m_tileX; }
    int  getTileY() const { return m_tileY; }
    int  getTargetTileX() const { return m_targetTileX; }
    int  getTargetTileY() const { return m_targetTileY; }
    int  getLastTileX() const { return m_lastTileX; }
    int  getLastTileY() const { return m_lastTileY; }
    int  getLastMoveTime() const { return m_lastMoveTime; }
    bool isAlive() const { return m_bAlive; }
    int  getHealth() const { return m_iHealth; }
    int  getMaxHealth() const { return MAX_HEALTH; }
    bool isInterpolating() const { return m_bMoving; }
    void die();
    bool takeDamage(int iCurrentTime, int amount = 1);
    void setHealth(int health);
    void restoreState(int tileX, int tileY, int targetTileX, int targetTileY, int screenX, int screenY, bool moving);
    void addExemptBomb(int tileX, int tileY);

    int getPixelCentreX() const { return (int)(m_fDrawX + m_iDrawWidth  / 2.0f); }
    int getPixelCentreY() const { return (int)(m_fDrawY + m_iDrawHeight / 2.0f); }
    PixelRect getBoundsRect() const { return PixelRect{m_fDrawX, m_fDrawY, (float)m_iDrawWidth, (float)m_iDrawHeight}; }

    // BFS pathfinding (avoids solid tiles, bombable obstacles, bombs)
    std::vector<std::pair<int,int>> computeBFSPath(
        int startX, int startY, int goalX, int goalY,
        bool avoidDanger = false) const;

    // BFS pathfinding that can walk through bombable obstacles for planning
    std::vector<std::pair<int,int>> computeBFSPathThroughFences(
        int startX, int startY, int goalX, int goalY) const;

    // Bomb capabilities
    int  getBombRange() const { return m_iBombRange; }
    void addBomb()  { m_iMaxBombs++; }
    void addSpeed() { m_fPixelSpeed *= 1.15f; }
    void addPower() { m_iBombRange++; }
    void applyDifficultyTuning(int speedPercent, int bombCooldownPercent);

protected:
    void moveToTile(int tx, int ty, int iCurrentTime);
    void changeTileToScreen();
    void updatePixelLerp(int iCurrentTime);

    // --- Tile queries ---
    // Check if a tile is walkable for enemies
    bool isTileWalkableForEnemy(int tx, int ty) const;
    bool isBombExempt(int tileX, int tileY) const;
    void updateExemptBombs();

    // --- Danger system (heat-map inspired by reference) ---
    // Fetch active bomb data from the engine
    std::vector<BombInfo> fetchBombs() const;
    // Get danger heat value for a tile (0 = safe, higher = more dangerous)
    float getHeatValue(int tx, int ty, const std::vector<BombInfo>& bombs) const;
    // Check if a specific tile is in any active bomb's blast zone
    bool isTileDangerous(int tx, int ty, const std::vector<BombInfo>& bombs) const;
    // Check if current tile is in danger from any active bomb
    bool isInDangerZone() const;
    // Find nearest safe tile via BFS (not in any bomb blast zone)
    std::pair<int,int> findSafeTile() const;
    // Check whether placing a bomb at current tile still leaves a safe escape
    bool hasSafeEscape() const;
    // Check if moving to tile (tx,ty) is safe (not in danger zone)
    bool isSafeToMoveTo(int tx, int ty) const;
    // Check if enemy can place a bomb
    bool canPlaceBomb(int iCurrentTime) const;
    // Request engine to place bomb at current tile
    void requestPlaceBomb(int iCurrentTime);
    // After placing a bomb, allow the actor to wait safely instead of
    // immediately chasing back into its own blast route.
    bool shouldHoldTacticalPosition(int iCurrentTime) const;
    // If an explosion is imminent nearby and this tile is already safe,
    // avoid stepping into trouble just to keep chasing or patrolling.
    bool shouldWaitOutNearbyExplosion() const;
    bool shouldStayInsteadOfMovingTo(int tx, int ty) const;
    // Check if player is on same row/col and within range with clear path
    bool isPlayerInBombRange() const;
    // Find adjacent bombable obstacle that blocks the BFS path to the player
    std::pair<int,int> findFenceBlockingPath() const;
    // Find the next reachable tile toward a position where an obstacle can be bombed.
    // Returns current tile if already adjacent, or {-1,-1} if none.
    std::pair<int,int> findStepTowardNearestBombableFence() const;
    // Fallback patrol step for unreachable goals; avoids immediate two-tile
    // oscillation when another safe option exists.
    std::pair<int,int> chooseFallbackStep(bool preferSafe = true) const;

    float m_fDrawX = 0.0f;
    float m_fDrawY = 0.0f;
    float m_fTargetX = 0.0f;
    float m_fTargetY = 0.0f;
    int   m_iLastPixelTime = 0;
    float m_fPixelSpeed;
    bool  m_bMoving = false;

    SpriteSheet<4,4> m_spriteSheet;

    Scykc5Engine*      m_pEngine;
    Scykc5TileManager* m_pTiles;
    Player*            m_pPlayer;

    int m_tileX, m_tileY;
    int m_targetTileX, m_targetTileY;
    int m_lastTileX, m_lastTileY;
    int m_lastMoveTime;
    bool m_bAlive;
    static const int MAX_HEALTH = 3;
    static const int HIT_INVULN_MS = 1200;
    static const int HIT_FLASH_MS = 120;
    int m_iHealth = MAX_HEALTH;
    int m_iInvulnerableUntil = 0;
    int m_iFlashUntil = 0;

    // Bomb stats
    int m_iBombCooldownMs = 3000;
    int m_iLastBombTime   = -9999;
    int m_iHoldUntilTime  = 0;
    int m_iBombRange      = 1;
    int m_iMaxBombs       = 1;
    std::vector<GridPos> m_exemptBombs;

    static const int COLS = 18;
    static const int ROWS = 10;
};
