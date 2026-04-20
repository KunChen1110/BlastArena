#pragma once
#include "DisplayableObject.h"
#include "AnimationStrip.h"

class Scykc5TileManager;
class Scykc5Engine;

class Bomb : public DisplayableObject
{
public:
    Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, int tileX, int tileY, int range = 1);
    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    bool isFinished() const { return m_finished; }
    int  getTileX()   const { return m_tileX; }
    int  getTileY()   const { return m_tileY; }

private:
    void changeTileToScreen();
    Scykc5Engine*      m_pEngine;
    Scykc5TileManager* m_pTiles;

    int m_tileX;
    int m_tileY;
    int m_range;

    AnimationStrip<3> m_pulseAnim;

    static const int BOMB_FUSE_MS = 1000;
    int  m_placeTime = 0;
    bool m_finished  = false;
};