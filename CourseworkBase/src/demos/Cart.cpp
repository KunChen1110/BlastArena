#include "header.h"
#include "Cart.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "UtilCollisionDetection.h"
#include "Player.h"

Cart::Cart(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, Player* pPlayer, int startTileX, int startTileY)
    : DisplayableObject(0,0,pEngine,pTiles->getTileWidth(),pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_pPlayer(pPlayer)
    , m_tileX(startTileX)
    , m_tileY(startTileY)
{
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;
    setVisible(true);
    changeTileToScreen();
}

void Cart::changeTileToScreen()
{
    m_iCurrentScreenX = m_pTiles->getScreenXForTileX(m_tileX);
    m_iCurrentScreenY = m_pTiles->getScreenYForTileY(m_tileY);
}

void Cart::virtDraw()
{
    if (!isVisible()) return;

    //cart is a purple triangle
    double halfTile = m_pTiles->getTileWidth()/2;
    getEngine()->drawForegroundTriangle(
        m_iCurrentScreenX,
        m_iCurrentScreenY,

        m_iCurrentScreenX+halfTile,
        m_iCurrentScreenY+m_pTiles->getTileWidth(),

        m_iCurrentScreenX+m_pTiles->getTileWidth(),
        m_iCurrentScreenY,

        0x9400D3
    );
}

void Cart::virtDoUpdate(int iCurrentTime)
{
    //cart move step by step
    if (iCurrentTime < m_lastMoveTime + MOVE_INTERVAL_MS) return;
    m_lastMoveTime = iCurrentTime;

    int nextTileX = m_tileX + m_dir;
    int nextTileY = m_tileY;

    //cart can only move in empty tile
    if (nextTileX >= m_pTiles->COLS - 1 || nextTileX <= 0)
    {
        m_dir = -m_dir; //change the direction
        nextTileX = m_tileX + m_dir; 
    } 

    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;    
    m_tileX=nextTileX;
    changeTileToScreen();
    
    m_pEngine->checkPlayerCartCollision();
}
