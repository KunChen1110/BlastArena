#include "header.h"
#include "Player.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

Player::Player(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    :DisplayableObject(0,0,pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
{
    m_tileX = m_startTileX;
    m_tileY = m_startTileY;
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;

    changeTileToScreen();
    setVisible(true);
}

void Player::virtDraw()
{
    if (!isVisible()) return;

    m_pEngine->drawForegroundRectangle(
        m_iCurrentScreenX,
        m_iCurrentScreenY,
        m_iCurrentScreenX + m_iDrawWidth - 1,
        m_iCurrentScreenY + m_iDrawHeight - 1,
        0x2E8B57
    );
}

//change tile coordinates to pixel coordinates
void Player::changeTileToScreen()
{
    m_iCurrentScreenX = m_pTiles->getScreenXForTileX(m_tileX);
    m_iCurrentScreenY = m_pTiles->getScreenYForTileY(m_tileY);
}

void Player::resetToStart()
{
    m_tileX = m_startTileX;
    m_tileY = m_startTileY;
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;
    changeTileToScreen();  
    redrawDisplay();
}

void Player::setMousePosition(int iScreenX, int iScreenY )
{
    if (!m_pTiles->isValidTilePosition(iScreenX, iScreenY)) return;

    int targetTileX = m_pTiles->getMapXForScreenX(iScreenX);
    int targetTileY = m_pTiles->getMapYForScreenY(iScreenY);

    //player's position can only set to empty and visited tiles
    if (m_pTiles->getMapValue(targetTileX, targetTileY) == 0 || m_pTiles->getMapValue(targetTileX, targetTileY) == 3)
    {   
        m_tileX = targetTileX;
        m_tileY = targetTileY;
        m_lastTileX = m_tileX;
        m_lastTileY = m_tileY;
        changeTileToScreen();  
        m_pEngine->checkPlayerCartCollision();
        redrawDisplay();
    }
}

void Player::addBomb()
{
    m_bombCount++;
}

void Player::addSpeed()
{
    if (m_moveIntervalMs > 60)
        m_moveIntervalMs -= 30;
}

void Player::virtDoUpdate(int iCurrentTime)
{
    //can not move too fast
    if (iCurrentTime < m_lastMoveTime + m_moveIntervalMs) return;

    //use action x y to remember the action
    int actionX = 0, actionY =0;
    if (m_pEngine->isKeyPressed(SDLK_UP)) actionY = -1;
    else if (m_pEngine->isKeyPressed(SDLK_DOWN)) actionY = 1;
    else if (m_pEngine->isKeyPressed(SDLK_LEFT)) actionX = -1;
    else if (m_pEngine->isKeyPressed(SDLK_RIGHT)) actionX = 1;

    //place the bomb
    else if (m_pEngine->isKeyPressed(SDLK_SPACE)) m_pEngine->tryPlaceBomb(m_tileX, m_tileY);
    
    int nextTileX = m_tileX + actionX;
    int nextTileY = m_tileY + actionY;

    //check whether the action is available
    if (m_pTiles->isWalkable(nextTileX,nextTileY))
    {
        //the tile will become visted, change the value and redraw that tile
        m_pTiles->setAndRedrawMapValueAt(m_tileX,m_tileY,3,m_pEngine,m_pEngine->getBackgroundSurface());
        m_pEngine->virtDrawStringsOnTop();

        //save the last tile coordinates for collision
        m_lastTileX = m_tileX;
        m_lastTileY = m_tileY;

        m_tileX = nextTileX;
        m_tileY = nextTileY;
        changeTileToScreen();
        
        m_pEngine->drawBackgroundString(300,425,"Press SPACE to place bomb",0x0000FF,NULL);

        m_lastMoveTime = iCurrentTime;
        m_pEngine->checkPlayerCartCollision();
        redrawDisplay();
    }

}
