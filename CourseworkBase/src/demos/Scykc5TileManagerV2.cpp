#include "header.h"
#include "Scykc5TileManagerV2.h"

Scykc5TileManagerV2::Scykc5TileManagerV2()
    : Scykc5TileManager()
{
}

void Scykc5TileManagerV2::virtDrawTileAt(
    BaseEngine* pEngine,
    DrawingSurface* pSurface,
    int iMapX, int iMapY,
    int iStartPositionScreenX,
    int iStartPositionScreenY
) const
{
    int value = getMapValue(iMapX, iMapY);

    if (value != powerup_bomb && value != powerup_speed)
    {
        // Delegate to base class for tiles 0-3
        Scykc5TileManager::virtDrawTileAt(
            pEngine, pSurface,
            iMapX, iMapY,
            iStartPositionScreenX, iStartPositionScreenY);
        return;
    }

    switch (value)
    {
        case powerup_bomb:
            // Green background
            pSurface->drawRectangle(
                iStartPositionScreenX,
                iStartPositionScreenY,
                iStartPositionScreenX + TILE_SIZE - 1,
                iStartPositionScreenY + TILE_SIZE - 1,
                0x00AA00);
            // Yellow oval as bomb icon
            pSurface->drawOval(
                iStartPositionScreenX + 5,
                iStartPositionScreenY + 5,
                iStartPositionScreenX + TILE_SIZE - 6,
                iStartPositionScreenY + TILE_SIZE - 6,
                0xFFFF00);
            break;

        case powerup_speed:
            // Blue background
            pSurface->drawRectangle(
                iStartPositionScreenX,
                iStartPositionScreenY,
                iStartPositionScreenX + TILE_SIZE - 1,
                iStartPositionScreenY + TILE_SIZE - 1,
                0x0055AA);
            // White triangle as lightning bolt hint
            pSurface->drawTriangle(
                iStartPositionScreenX + 5,
                iStartPositionScreenY + TILE_SIZE - 5,
                iStartPositionScreenX + TILE_SIZE / 2,
                iStartPositionScreenY + 5,
                iStartPositionScreenX + TILE_SIZE - 5,
                iStartPositionScreenY + TILE_SIZE - 5,
                0xFFFFFF);
            break;

        default:
            break;
    }
}

bool Scykc5TileManagerV2::isWalkable(int tileX, int tileY) const
{
    if (tileX < 0 || tileX >= COLS || tileY < 0 || tileY >= ROWS) return false;
    int val = getMapValue(tileX, tileY);
    return val == empty || val == visited || val == powerup_bomb || val == powerup_speed;
}

void Scykc5TileManagerV2::collectPowerUp(int tileX, int tileY, BaseEngine* engine, DrawingSurface* bgSurface)
{
    setAndRedrawMapValueAt(tileX, tileY, 0, engine, bgSurface);
    // Flash a green indicator in the HUD area to show power-up collected
    bgSurface->drawRectangle(700, 5, 760, 70, 0x00FF00);
}
