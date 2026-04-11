#pragma once
#include "DisplayableObject.h"
#include <vector>
#include <utility>

class Scykc5Engine;
class Scykc5TileManager;
class Player;

class Enemy : public DisplayableObject
{
public:
    Enemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
          int startTileX, int startTileY, int moveIntervalMs);
    virtual ~Enemy();

    // Pure virtual — subclasses implement their AI
    virtual void virtDoUpdate(int iCurrentTime) override = 0;

    // Default draw — colored oval (subclasses override getColor for different color)
    void virtDraw() override;
    virtual unsigned int getColor() const { return 0x808080; } // gray default

    int  getTileX() const { return m_tileX; }
    int  getTileY() const { return m_tileY; }
    int  getLastTileX() const { return m_lastTileX; }
    int  getLastTileY() const { return m_lastTileY; }
    int  getLastMoveTime() const { return m_lastMoveTime; }
    bool isAlive() const { return m_bAlive; }
    void die();  // marks dead, makes invisible

    // BFS shared by ChaserEnemy and PredictorEnemy
    // Returns tile path from (startX,startY) to (goalX,goalY). Empty if unreachable.
    std::vector<std::pair<int,int>> computeBFSPath(
        int startX, int startY, int goalX, int goalY) const;

protected:
    // Move to the given tile (updates m_lastTile*, m_tileX/Y, screen pos, time)
    void moveToTile(int tx, int ty, int iCurrentTime);
    void changeTileToScreen();

    Scykc5Engine*      m_pEngine;
    Scykc5TileManager* m_pTiles;
    Player*            m_pPlayer;

    int m_tileX, m_tileY;
    int m_lastTileX, m_lastTileY;
    int m_lastMoveTime;
    int m_moveIntervalMs;
    bool m_bAlive;

    static const int COLS = 36;
    static const int ROWS = 20;
};
