#pragma once
#include "DisplayableObject.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "SpriteSheet.h"
#include "GameplayLogic.h"
#include <vector>

class Player : public DisplayableObject
{
public:
    Player(Scykc5Engine* pEngine, Scykc5TileManager* pTile);

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;
    void virtKeyDown(int iKeyCode) override;
    void virtKeyUp(int iKeyCode) override;
    void setMousePosition(int iScreenX, int iScreenY);
    void resetToStart();

    int getTileX() const { return m_anchorTileX; }
    int getTileY() const { return m_anchorTileY; }

    int getLastTileX() const { return m_lastAnchorTileX; }
    int getLastTileY() const { return m_lastAnchorTileY; }
    int getLastMoveTime() const { return m_lastMoveTime; }

    int getBombCount() const { return m_bombCount; }
    int getBombRange() const { return m_bombRange; }
    int getHealth() const { return m_iHealth; }
    int getMaxHealth() const { return MAX_HEALTH; }
    bool isAlive() const { return m_iHealth > 0; }
    bool takeDamage(int iCurrentTime, int amount = 1);
    void setHealth(int health) { m_iHealth = GameplayLogic::visibleHeartCount(health, MAX_HEALTH); }
    void addBomb();
    void addSpeed();
    void addPower();
    void setBombCount(int count) { m_bombCount = count; }
    void setBombRange(int range) { m_bombRange = range; }
    void restoreState(int screenX, int screenY, bool moving, int anchorTileX, int anchorTileY);

    int getPixelCentreX() const { return (int)(m_fDrawX + m_iDrawWidth / 2.0f); }
    int getPixelCentreY() const { return (int)(m_fDrawY + m_iDrawHeight / 2.0f); }
    bool hasVisiblePixelAtScreen(int screenX, int screenY) const;

    bool isMoving() const { return m_bMoving; }
    PixelRect getBoundsRect() const { return PixelRect{m_fDrawX, m_fDrawY, (float)m_iDrawWidth, (float)m_iDrawHeight}; }
    std::vector<GridPos> getOccupiedTiles() const;
    static const int DEFAULT_MAX_HEALTH = 3;

    // Bomb walk-through: player can walk off a bomb they just placed,
    // but once fully clear it becomes solid (classic Bomberman mechanic).
    void addExemptBomb(int tileX, int tileY);
    void clearExemptBombs();

private:
    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;

    int m_startTileX = 1;
    int m_startTileY = 1;
    int m_anchorTileX = 1;
    int m_anchorTileY = 1;
    int m_lastAnchorTileX = 1;
    int m_lastAnchorTileY = 1;
    int m_lastMoveTime = 0;

    int m_bombCount = 1;
    int m_bombRange = 1;
    static const int MAX_HEALTH = DEFAULT_MAX_HEALTH;
    static const int HIT_INVULN_MS = 1200;
    static const int HIT_FLASH_MS = 120;
    int m_iHealth = MAX_HEALTH;
    int m_iInvulnerableUntil = 0;
    int m_iFlashUntil = 0;
    bool m_bBombKeyWasDown = false;

    bool m_bArrowDown[4] = { false, false, false, false };
    int  m_iArrowOrder[4] = { 0, 0, 0, 0 };
    int  m_iNextArrowOrder = 1;

    float m_fDrawX = 0.0f;
    float m_fDrawY = 0.0f;
    bool  m_bMoving = false;
    int   m_iLastPixelTime = 0;

    float m_fPixelSpeed = 70.0f / 250.0f;

    SpriteSheet<4,4> m_spriteSheet;

    // Bomb tiles the player is allowed to walk through (just placed, haven't left yet)
    std::vector<GridPos> m_exemptBombs;

    void refreshAnchorTile(int iCurrentTime);
    void updateExemptBombs();
    bool canOccupyPosition(float nextX, float nextY) const;
    bool isTilePassable(int tileX, int tileY) const;
    bool isBombExempt(int tileX, int tileY) const;
    GridPos getAnchorTileFromCurrentPosition(MovementBias bias = {0, 0}) const;
    MovementBias currentInputBias() const;
    GridPos getBestBombTile() const;
};
