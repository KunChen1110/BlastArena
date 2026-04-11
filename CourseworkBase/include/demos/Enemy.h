#pragma once
#include "DisplayableObject.h"
#include "AnimationStrip.h"
#include <vector>
#include <utility>
#include <cmath>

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

    // Default draw — color-animated oval; subclasses override getColor for tint
    void virtDraw() override;
    virtual unsigned int getColor() const { return 0x808080; } // gray default

    int  getTileX() const { return m_tileX; }
    int  getTileY() const { return m_tileY; }
    int  getLastTileX() const { return m_lastTileX; }
    int  getLastTileY() const { return m_lastTileY; }
    int  getLastMoveTime() const { return m_lastMoveTime; }
    bool isAlive() const { return m_bAlive; }
    void die();  // marks dead, makes invisible

    // Pixel-position centre for circle collision
    int getPixelCentreX() const { return (int)(m_fDrawX + m_iDrawWidth  / 2.0f); }
    int getPixelCentreY() const { return (int)(m_fDrawY + m_iDrawHeight / 2.0f); }

    // BFS shared by ChaserEnemy and PredictorEnemy
    std::vector<std::pair<int,int>> computeBFSPath(
        int startX, int startY, int goalX, int goalY) const;

protected:
    void moveToTile(int tx, int ty, int iCurrentTime);
    void changeTileToScreen();

    // Smooth pixel draw position (lerps toward tile screen pos)
    void updatePixelLerp(int iCurrentTime);
    float m_fDrawX = 0.0f;
    float m_fDrawY = 0.0f;
    float m_fTargetX = 0.0f;
    float m_fTargetY = 0.0f;
    int   m_iLastPixelTime = 0;
    static constexpr float ENEMY_PIXEL_SPEED = 35.0f / 200.0f; // px/ms

    AnimationStrip<3> m_idleAnim;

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
