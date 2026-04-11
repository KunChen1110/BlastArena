#include "header.h"
#include "Bomb.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

Bomb::Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, int tileX, int tileY, int range)
    : DisplayableObject(0, 0, pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_tileX(tileX)
    , m_tileY(tileY)
    , m_range(range)
    , m_finished(false)
{
    m_placeTime = pEngine->getModifiedTime();
    changeTileToScreen();
    setVisible(true);
}

void Bomb::changeTileToScreen()
{
    m_iCurrentScreenX = m_pTiles->getScreenXForTileX(m_tileX);
    m_iCurrentScreenY = m_pTiles->getScreenYForTileY(m_tileY);
}

void Bomb::virtDraw()
{
    if (!isVisible()) return;
    getEngine()->drawForegroundOval(
        m_iCurrentScreenX,
        m_iCurrentScreenY,
        m_iCurrentScreenX + m_iDrawWidth - 1,
        m_iCurrentScreenY + m_iDrawHeight - 1,
        0x2F4F4F
    );
}

void Bomb::virtDoUpdate(int iCurrentTime)
{
    if (m_finished) return;

    if (iCurrentTime - m_placeTime >= BOMB_FUSE_MS)
    {
        m_pEngine->explodeAt(m_tileX, m_tileY, m_range);
        setVisible(false);
        m_finished = true;
    }
    redrawDisplay();
}

