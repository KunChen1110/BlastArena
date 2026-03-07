#pragma once
#include "DisplayableObject.h"

class Scykc5TileManager;
class Scykc5Engine;

class Bomb : public DisplayableObject
{
public:
    Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles);
    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;
    void placeAt(int tileX, int tileY);

private:
    void changeTileToScreen();
    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;

    int m_tileX;
    int m_tileY;

    static const int BOMB_FUSE_MS = 1000;
    int m_placeTime = 0;
    bool m_finished = true; //the bomb can be explode
};