#pragma once
#include "DisplayableObject.h"

class Scykc5Engine;
class Scykc5TileManager;
class UtilCollisionDetection;
class Player;

class Cart : public DisplayableObject
{
public:
    Cart(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, Player* pPlayer, int startTileX, int startTileY);

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    int getTileX() const {return m_tileX;}
    int getTileY() const {return m_tileY;}

    int getLastTileX() const { return m_lastTileX; }
    int getLastTileY() const { return m_lastTileY; }
    int getLastMoveTime() const { return m_lastMoveTime; }

private:
    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;
    Player* m_pPlayer;

    int m_tileX;
    int m_tileY;
    int m_lastTileX;
    int m_lastTileY;

    int m_lastMoveTime = 0;
    int m_dir = 1; //+1 means right, -1 means left

    static const int MOVE_INTERVAL_MS = 200;

    void changeTileToScreen();
};
