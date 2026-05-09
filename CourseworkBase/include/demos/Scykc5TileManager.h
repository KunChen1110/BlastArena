#pragma once
#include "TileManager.h"
#include "AlphaImage.h"

class Scykc5TileManager : public TileManager{
public:

    static const int TILE_SIZE = 70;
    static const int COLS = 18;
    static const int ROWS = 10;

    enum TileType : int
    {
        empty = 0,
        wall  = 1,   // game boundary tile
        fence = 2,   // destructible brick/fence
        visited = 3,
        powerup_bomb  = 4,
        powerup_speed = 5,
        bomb_tile     = 6,
        powerup_power = 7,
        stone = 8,   // indestructible interior tile
        switch_tile = 9,   // explosive-triggered mechanism
        door_tile   = 10,  // locked passage opened by switch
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
    int getScreenYForTileY(int tileY) const;

    // Clear a power-up tile and draw a HUD flash indicator
    void collectPowerUp(int tileX, int tileY, BaseEngine* engine, DrawingSurface* bgSurface);

private:
    int ROOM_LEFT = 20;
    int ROOM_TOP = 100;
    SimpleImage image;         // wall sprite (boundary)
    SimpleImage m_imgGrass;   // grass floor tile
    SimpleImage m_imgStone;   // indestructible interior tile
    SimpleImage m_imgSwitch;  // bomb-triggered switch tile
    SimpleImage m_imgDoor;    // locked door tile
    AlphaImage m_imgFenceObj;  // fence overlay sprite (RGBA for clean edges)
};
