#pragma once
#include "DisplayableObject.h"
#include "AnimationStrip.h"
#include <vector>
#include <utility>

class Scykc5Engine;
class Scykc5TileManager;

class Explosion : public DisplayableObject
{
public:
    Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles);

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    //trigger() accept a set of coordinates of blast tiles and the explosion effect time from Scykc5Engine
    void trigger(const std::vector<std::pair<int,int>>& blastTiles,int startTime);

private:
    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;

    static const int EXPLOSION_MS = 360;  // 6 frames × 60ms
    AnimationStrip<6> m_blastAnim;
    std::vector<std::pair<int,int>> m_blastTiles;
    int m_startTime = 0;
    bool m_active = false;
};