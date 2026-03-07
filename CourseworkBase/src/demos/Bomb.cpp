#include "header.h"
#include "Bomb.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

Bomb::Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0, 0, pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
{
    //record the time of placing a bomb
    m_placeTime = pEngine->getModifiedTime();
    setVisible(true);
    changeTileToScreen();
}

//placeAt() is triggered by tryPlaceBomb() in Scykc5Engine, which make the bomb visable at (tileX,tileY)
void Bomb::placeAt(int tileX, int tileY)
{
    m_tileX = tileX;
    m_tileY = tileY;
    m_placeTime = m_pEngine->getModifiedTime();
    m_finished = false;  //the bomb has not exploded
    setVisible(true);
    changeTileToScreen();
    redrawDisplay();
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
    //if the bomb have been exploded, do not need to count down the time
    if (m_finished) return; 

    if (iCurrentTime - m_placeTime >= BOMB_FUSE_MS)
    {
        m_pEngine->explodeAt(m_tileX,m_tileY);
        setVisible(false);  // the bomb disapears
        m_finished=true; //the bomb has exploded and has not place a new bomb
    }
    redrawDisplay();
}

