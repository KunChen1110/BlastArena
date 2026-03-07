#include "header.h"
#include "Scykc5TileManager.h"

Scykc5TileManager::Scykc5TileManager()
    : TileManager(TILE_SIZE, TILE_SIZE, COLS, ROWS)
{
   image = ImageManager::loadImage("resources/wall.png",true);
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
        
        switch (value){
            case empty:
                colour = 0xFFFFFF;
                break;
            case wall:
                pSurface->drawRectangle(
                iStartPositionScreenX,
                iStartPositionScreenY,
                iStartPositionScreenX + getTileWidth() - 1,
                iStartPositionScreenY + getTileHeight() - 1,
                0x202060
                );
                image.renderImage(
                    pSurface,
                    0,0,
                    iStartPositionScreenX,
                    iStartPositionScreenY,
                    image.getWidth(),
                    image.getHeight()
                );
                return;
            case fence:
                colour = 0xA0522D;
                break;
            case visited:
                colour = 0xDCDCDC;
        }

        pEngine->drawBackgroundRectangle(
        iStartPositionScreenX,
        iStartPositionScreenY,
        iStartPositionScreenX + getTileWidth() -1 ,
        iStartPositionScreenY + getTileHeight() -1,
        colour
    );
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