#include "header.h"
#include "Scykc5TileManager.h"

Scykc5TileManager::Scykc5TileManager()
    : TileManager(TILE_SIZE, TILE_SIZE, COLS, ROWS)
{
    image         = ImageManager::loadImage("resources/tile_wall.png",        true);
    m_imgGrass    = ImageManager::loadImage("resources/tile_grass.png",  true);
    m_imgStone    = ImageManager::loadImage("resources/tile_stone.png",       true);
    m_imgSwitch   = ImageManager::loadImage("resources/tile_switch.png", true);
    m_imgDoor     = ImageManager::loadImage("resources/tile_door.png",   true);
    m_imgFenceObj.load("resources/tile_fence.png");
}

void Scykc5TileManager::virtDrawTileAt(
        BaseEngine* pEngine,
        DrawingSurface* pSurface,
        int iMapX, int iMapY,
        int iStartPositionScreenX,
        int iStartPositionScreenY
    ) const{
        int value = getMapValue(iMapX, iMapY);
        int tw = getTileWidth();
        int th = getTileHeight();

        switch (value){
            case empty:
            case visited:
            case bomb_tile:
            case powerup_power:
                // Draw grass floor tile (bomb/powerup objects render on top)
                if (m_imgGrass.exists())
                    m_imgGrass.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xC8A064);
                return;

            case wall:
                if (image.exists())
                    image.renderImageWithMask(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY,
                        tw, th, 0xFF00FF);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0x202060);
                return;

            case stone:
                if (m_imgStone.exists())
                    m_imgStone.renderImageWithMask(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY,
                        tw, th, 0xFF00FF);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0x505050);
                return;

            case switch_tile:
                if (m_imgSwitch.exists())
                    m_imgSwitch.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                {
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0x1c1c1c);
                    pSurface->drawRectangle(
                        iStartPositionScreenX + 8, iStartPositionScreenY + 8,
                        iStartPositionScreenX + tw - 9, iStartPositionScreenY + th - 9,
                        0x4a3800);
                    pSurface->drawOval(
                        iStartPositionScreenX + 22, iStartPositionScreenY + 22,
                        iStartPositionScreenX + tw - 23, iStartPositionScreenY + th - 23,
                        0xd4a800);
                }
                return;

            case door_tile:
                if (m_imgDoor.exists())
                    m_imgDoor.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                {
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0x4a1200);
                    pSurface->drawRectangle(
                        iStartPositionScreenX + 8, iStartPositionScreenY + 8,
                        iStartPositionScreenX + tw - 9, iStartPositionScreenY + th - 9,
                        0x3a0e00);
                    pSurface->drawRectangle(
                        iStartPositionScreenX + 24, iStartPositionScreenY + 32,
                        iStartPositionScreenX + tw - 25, iStartPositionScreenY + th - 17,
                        0x8b2500);
                    pSurface->drawOval(
                        iStartPositionScreenX + 24, iStartPositionScreenY + 18,
                        iStartPositionScreenX + tw - 25, iStartPositionScreenY + 42,
                        0x8b2500);
                    pSurface->drawOval(
                        iStartPositionScreenX + 31, iStartPositionScreenY + 25,
                        iStartPositionScreenX + tw - 32, iStartPositionScreenY + 41,
                        0x3a0e00);
                }
                return;

            case fence:
                // Layer 1: grass floor underneath
                if (m_imgGrass.exists())
                    m_imgGrass.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0xC8A064);
                // Layer 2: fence object sprite on top
                if (m_imgFenceObj.exists())
                    m_imgFenceObj.render(pSurface,
                        0, 0, m_imgFenceObj.getWidth(), m_imgFenceObj.getHeight(),
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX + 4, iStartPositionScreenY + 4,
                        iStartPositionScreenX + tw - 5, iStartPositionScreenY + th - 5,
                        0xA0522D);
                return;

            case powerup_bomb:
                // Green background
                pSurface->drawRectangle(
                    iStartPositionScreenX, iStartPositionScreenY,
                    iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                    0x00AA00);
                // Yellow oval as bomb icon
                pSurface->drawOval(
                    iStartPositionScreenX + 5,
                    iStartPositionScreenY + 5,
                    iStartPositionScreenX + tw - 6,
                    iStartPositionScreenY + th - 6,
                    0xFFFF00);
                return;

            case powerup_speed:
                // Blue background
                pSurface->drawRectangle(
                    iStartPositionScreenX, iStartPositionScreenY,
                    iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                    0x0055AA);
                // White triangle as lightning bolt hint
                pSurface->drawTriangle(
                    iStartPositionScreenX + 5,
                    iStartPositionScreenY + th - 5,
                    iStartPositionScreenX + tw / 2,
                    iStartPositionScreenY + 5,
                    iStartPositionScreenX + tw - 5,
                    iStartPositionScreenY + th - 5,
                    0xFFFFFF);
                return;

            default:
                // Draw grass floor for any unknown tile type
                if (m_imgGrass.exists())
                    m_imgGrass.renderImage(pSurface, 0, 0,
                        iStartPositionScreenX, iStartPositionScreenY, tw, th);
                else
                    pSurface->drawRectangle(
                        iStartPositionScreenX, iStartPositionScreenY,
                        iStartPositionScreenX + tw - 1, iStartPositionScreenY + th - 1,
                        0x6B8E23);
                return;
        }
}

int Scykc5TileManager::getScreenXForTileX(int tileX) const
{
    return ROOM_LEFT + tileX * getTileWidth();
}

int Scykc5TileManager::getScreenYForTileY(int tileY) const
{
    return ROOM_TOP + tileY * getTileHeight();
}

bool Scykc5TileManager::isWalkable(int tileX, int tileY) const {
    if (tileX<0 || tileX>=COLS || tileY<0 || tileY >=ROWS) return false;
    int val = getMapValue(tileX, tileY);
    if (val == door_tile || val == switch_tile)
        return false;
    return val == empty || val == visited || val == powerup_bomb || val == powerup_speed || val == powerup_power;
}

void Scykc5TileManager::collectPowerUp(int tileX, int tileY, BaseEngine* engine, DrawingSurface* bgSurface)
{
    setAndRedrawMapValueAt(tileX, tileY, 0, engine, bgSurface);
}
