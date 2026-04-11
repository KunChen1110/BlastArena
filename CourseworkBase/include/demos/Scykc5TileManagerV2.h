#pragma once
#include "Scykc5TileManager.h"

class Scykc5TileManagerV2 : public Scykc5TileManager
{
public:
    // Tile type constants extending the base enum
    static const int powerup_bomb  = 4;
    static const int powerup_speed = 5;

    Scykc5TileManagerV2();

    // Override to draw new tile types (4 and 5); delegates to base for 0-3
    void virtDrawTileAt(
        BaseEngine* pEngine,
        DrawingSurface* pSurface,
        int iMapX, int iMapY,
        int iStartPositionScreenX,
        int iStartPositionScreenY
    ) const override;

    // Override to also allow power-up tiles (4 and 5) as walkable
    bool isWalkable(int tileX, int tileY) const override;

    // Clear a power-up tile and draw a HUD flash indicator
    void collectPowerUp(int tileX, int tileY, BaseEngine* engine, DrawingSurface* bgSurface);
};
