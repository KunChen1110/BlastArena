#pragma once
#include "TileManager.h"

class Scykc5TileManager : public TileManager{
public:

    static const int TILE_SIZE = 35;
    static const int COLS=36;
    static const int ROWS = 20;

    enum TileType : int 
    {
        empty = 0,
        wall = 1,
        fence = 2,
        visited = 3,
    };
    Scykc5TileManager();

    void virtDrawTileAt(
        BaseEngine* pEngine,
        DrawingSurface* pSurface,
        int iMapX, int iMapY,
        int iStartPositionScreenX,
        int iStartPositionScreenY
    ) const override;

    //check whether the tile is walkable
    virtual bool isWalkable(int tileX, int tileY) const;

    //get the pos from tile
    int getScreenXForTileX(int tileX) const;
    int getScreenYForTileY(int tileX) const;

private:
    int ROOM_LEFT = 20;
    int ROOM_TOP = 100;
    SimpleImage image;        // wall sprite
    SimpleImage m_imgEarth;   // earth floor tile
    SimpleImage m_imgGrass;   // grass floor tile
    SimpleImage m_imgFenceObj; // fence overlay sprite
};