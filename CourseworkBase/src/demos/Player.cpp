#include "header.h"
#include "Player.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include <cmath>

// Walk animation: 4 frames at 150ms each
static const unsigned int PLAYER_COLORS[4] = { 0x1A6B3A, 0x2E8B57, 0x3EAB6A, 0x2E8B57 };

Player::Player(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    :DisplayableObject(0,0,pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_walkAnim(150)
{
    m_tileX = m_startTileX;
    m_tileY = m_startTileY;
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;

    // Try loading sprites; falls back to color animation if absent
    const std::string paths[4] = {
        "resources/player_walk0.png",
        "resources/player_walk1.png",
        "resources/player_walk2.png",
        "resources/player_walk3.png"
    };
    m_walkAnim.loadFrames(paths);

    // Initialize pixel draw position to tile position
    float startX = (float)m_pTiles->getScreenXForTileX(m_tileX);
    float startY = (float)m_pTiles->getScreenYForTileY(m_tileY);
    m_fDrawX   = startX;
    m_fDrawY   = startY;
    m_fTargetX = startX;
    m_fTargetY = startY;
    m_iLastPixelTime = 0;

    changeTileToScreen();
    setVisible(true);
}

void Player::virtDraw()
{
    if (!isVisible()) return;

    if (m_walkAnim.isLoaded())
    {
        m_walkAnim.currentFrame().renderImageWithMask(
            m_pEngine->getForegroundSurface(),
            0, 0,
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight,
            0xFF00FF);  // magenta = transparent mask
    }
    else
    {
        // Color-cycle animation: different green shades per frame
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX,
            m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1,
            m_iCurrentScreenY + m_iDrawHeight - 1,
            PLAYER_COLORS[m_walkAnim.currentIndex()]);
    }
}

// Sets the pixel target when the logical tile position changes.
// Does NOT snap the draw position — that lerps smoothly each frame.
void Player::changeTileToScreen()
{
    m_fTargetX = (float)m_pTiles->getScreenXForTileX(m_tileX);
    m_fTargetY = (float)m_pTiles->getScreenYForTileY(m_tileY);
    m_bMoving  = true;
    // Screen coords are updated continuously by updatePixelLerp()
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
}

// Interpolate draw position toward target at PIXEL_SPEED px/ms.
void Player::updatePixelLerp(int iCurrentTime)
{
    if (!m_bMoving) return;

    int dt = iCurrentTime - m_iLastPixelTime;
    if (dt <= 0) return;
    m_iLastPixelTime = iCurrentTime;

    float dx = m_fTargetX - m_fDrawX;
    float dy = m_fTargetY - m_fDrawY;
    float dist = std::sqrt(dx * dx + dy * dy);

    float step = PIXEL_SPEED * (float)dt;
    if (dist <= step || dist < 0.5f)
    {
        // Snap to target
        m_fDrawX  = m_fTargetX;
        m_fDrawY  = m_fTargetY;
        m_bMoving = false;
    }
    else
    {
        m_fDrawX += dx / dist * step;
        m_fDrawY += dy / dist * step;
    }

    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
}

void Player::resetToStart()
{
    m_tileX = m_startTileX;
    m_tileY = m_startTileY;
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;
    // Snap draw position immediately on reset (no lerp)
    m_fDrawX  = (float)m_pTiles->getScreenXForTileX(m_tileX);
    m_fDrawY  = (float)m_pTiles->getScreenYForTileY(m_tileY);
    m_fTargetX = m_fDrawX;
    m_fTargetY = m_fDrawY;
    m_bMoving  = false;
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
    redrawDisplay();
}

void Player::setMousePosition(int iScreenX, int iScreenY )
{
    if (!m_pTiles->isValidTilePosition(iScreenX, iScreenY)) return;

    int targetTileX = m_pTiles->getMapXForScreenX(iScreenX);
    int targetTileY = m_pTiles->getMapYForScreenY(iScreenY);

    int val = m_pTiles->getMapValue(targetTileX, targetTileY);
    if (val == 0 || val == 3)
    {
        m_tileX = targetTileX;
        m_tileY = targetTileY;
        m_lastTileX = m_tileX;
        m_lastTileY = m_tileY;
        // Teleport snaps draw position immediately (mouse click, not key movement)
        m_fDrawX  = (float)m_pTiles->getScreenXForTileX(m_tileX);
        m_fDrawY  = (float)m_pTiles->getScreenYForTileY(m_tileY);
        m_fTargetX = m_fDrawX;
        m_fTargetY = m_fDrawY;
        m_bMoving  = false;
        m_iCurrentScreenX = (int)m_fDrawX;
        m_iCurrentScreenY = (int)m_fDrawY;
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
    // Always advance pixel interpolation regardless of input throttle
    updatePixelLerp(iCurrentTime);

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
        m_walkAnim.update(iCurrentTime);

        m_lastMoveTime = iCurrentTime;
        m_pEngine->checkPlayerCartCollision();
        redrawDisplay();
    }

}
