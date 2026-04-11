#pragma once
#include "DisplayableObject.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "AnimationStrip.h"

class Player : public DisplayableObject
{
public: 
    Player(Scykc5Engine* pEngine, Scykc5TileManager* pTile);

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;
    void setMousePosition( int iScreenX, int iScreenY );
    void resetToStart();

    int getTileX() const { return m_tileX; }
    int getTileY() const { return m_tileY; }

    int getLastTileX() const { return m_lastTileX; }
    int getLastTileY() const { return m_lastTileY; }
    int getLastMoveTime() const { return m_lastMoveTime; }

    int getBombCount() const { return m_bombCount; }
    void addBomb();    // called when ExtraBomb power-up collected
    void addSpeed();   // called when SpeedBoost power-up collected

private:
    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;

    int m_tileX;
    int m_tileY;

    int m_startTileX = 1;
    int m_startTileY = 1;

    int m_lastTileX;
    int m_lastTileY;

    int m_lastMoveTime = 0;
    int m_moveIntervalMs = 120;

    int m_bombCount = 1;

    AnimationStrip<4> m_walkAnim;

    void changeTileToScreen();
};
