#include "header.h"
#include "Scykc5TileManager.h"

Scykc5TileManager::Scykc5TileManager()
    : TileManager(TILE_SIZE, TILE_SIZE, COLS, ROWS)
{
    image         = ImageManager::loadImage("resources/wall.png",        true);
    m_imgEarth    = ImageManager::loadImage("resources/tile_earth.png",  true);
    m_imgGrass    = ImageManager::loadImage("resources/tile_grass.png",  true);
    m_imgFenceObj = ImageManager::loadImage("resources/fence_sprite.png", true);
}

void Scykc5TileManager::virtDrawTileAt(
        BaseEngine* pEngine,
        DrawingSurface* pSurface,
        int iMapX, int iMapY,
        int iStartPositionScreenX,
        int iStartPositionScreenY
    ) const{
        int value = getMapValue(iMapX, iMapY);
        unsigned int colour;
        
        int tw = getTileWidth();
        int th = getTileHeight();

        // Deterministic per-tile floor choice: ~60% earth, ~40% grass
        bool useGrass = ((iMapX * 2083 + iMapY * 739) % 5) >= 3;
        const SimpleImage& floorImg = (useGrass && m_imgGrass.exists()) ? m_imgGrass : m_imgEarth;

        switch (value){
            case empty:
            case visited:
                // Draw randomly chosen floor tile
                if (floorImg.exists())
                    floorImg.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xC8A064);
                return;

            case wall:
                pSurface->drawRectangle(
                    iStartPositionScreenX, iStartPositionScreenY,
                    iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                    0x202060);
                image.renderImage(pSurface, 0, 0,
                    iStartPositionScreenX, iStartPositionScreenY,
                    image.getWidth(), image.getHeight());
                return;

            case fence:
                // Layer 1: floor tile underneath (same hash as if it were empty)
                if (floorImg.exists())
                    floorImg.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xC8A064);
                // Layer 2: fence object sprite on top
                if (m_imgFenceObj.exists())
                    m_imgFenceObj.renderImageWithMask(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th,
                        0xFF00FF);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX + 4, iStartPositionScreenY + 4,
                        iStartPositionScreenX + tw - 5, iStartPositionScreenY + th - 5,
                        0xA0522D);
                return;

            default:
                pSurface->drawRectangle(
                    iStartPositionScreenX, iStartPositionScreenY,
                    iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                    0x808080);
                return;
        }
}

int Scykc5TileManager::getScreenXForTileX(int tileX) const
{
    return ROOM_LEFT + tileX * getTileWidth();
}

int Scykc5TileManager::getScreenYForTileY(int tileX) const
{
    return ROOM_TOP + tileX * getTileHeight();
}

bool Scykc5TileManager::isWalkable(int tileX, int tileY) const {
    if (tileX<0 || tileX>=COLS || tileY<0 || tileY >=ROWS) return false;
    return getMapValue(tileX,tileY) == empty || getMapValue(tileX,tileY) == visited; 
}