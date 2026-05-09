#pragma once
#include "DisplayableObject.h"
#include "AnimationStrip.h"
#include "GameOutcome.h"

class Scykc5TileManager;
class Scykc5Engine;

class Bomb : public DisplayableObject
{
public:
    Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, int tileX, int tileY, int range = 1, BombOwner owner = BombOwner::Player, int fuseMs = FUSE_MS);
    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    bool isFinished() const { return m_finished; }
    int  getTileX()   const { return m_tileX; }
    int  getTileY()   const { return m_tileY; }
    int  getRange()   const { return m_range; }
    int  getFuseMs()  const { return m_fuseMs; }
    BombOwner getOwner() const { return m_owner; }
    int  getRemainingFuseMs(int iCurrentTime) const;
    void forceFinish()      { setVisible(false); m_finished = true; }
    static const int FUSE_MS = 2500;

private:
    void changeTileToScreen();
    Scykc5Engine*      m_pEngine;
    Scykc5TileManager* m_pTiles;

    int m_tileX;
    int m_tileY;
    int m_range;
    BombOwner m_owner;

    AnimationStrip<3> m_frames;
    static const int FRAME_MS = 200;

    int  m_placeTime = 0;
    int  m_fuseMs = FUSE_MS;
    bool m_finished  = false;
};
