#include "header.h"
#include "Scykc5TileManager.h"

Scykc5TileManager::Scykc5TileManager()
    : TileManager(TILE_SIZE, TILE_SIZE, COLS, ROWS)
{
    image       = ImageManager::loadImage("resources/wall.png",     true);
    m_imgFloor  = ImageManager::loadImage("resources/tile_earth.png", true);
    m_imgFence  = ImageManager::loadImage("resources/tile_grass.png", true);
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

        switch (value){
            case empty:
            case visited:
                if (m_imgFloor.exists())
                {
                    m_imgFloor.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                }
                else
                {
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xFFFFFF);
                }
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
                if (m_imgFence.exists())
                {
                    m_imgFence.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                }
                else
                {
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xA0522D);
                }
                return;
        }

        pSurface->drawRectangle(
            iStartPositionScreenX, iStartPositionScreenY,
            iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
            0x808080);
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