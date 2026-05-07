#include "header.h"
#include "Bomb.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

Bomb::Bomb(Scykc5Engine* pEngine, Scykc5TileManager* pTiles, int tileX, int tileY, int range, BombOwner owner)
    : DisplayableObject(0, 0, pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_tileX(tileX)
    , m_tileY(tileY)
    , m_range(range)
    , m_owner(owner)
    , m_finished(false)
{
    m_frames[0].load("resources/bomb1.png");
    m_frames[1].load("resources/bomb2.png");
    m_frames[2].load("resources/bomb3.png");

    m_placeTime = pEngine->getModifiedTime();
    m_iLastFrameTime = m_placeTime;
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

    if (m_frames[m_iFrame].exists())
    {
        const AlphaImage& frame = m_frames[m_iFrame];
        frame.render(
            m_pEngine->getForegroundSurface(),
            0, 0, frame.getWidth(), frame.getHeight(),
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight);
    }
    else
    {
        unsigned int col = (m_iFrame == 1) ? 0x708090 : 0x2F4F4F;
        getEngine()->drawForegroundOval(
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1,
            m_iCurrentScreenY + m_iDrawHeight - 1,
            col);
        getEngine()->drawForegroundOval(
            m_iCurrentScreenX + m_iDrawWidth/2 - 3,
            m_iCurrentScreenY + 2,
            m_iCurrentScreenX + m_iDrawWidth/2 + 3,
            m_iCurrentScreenY + 8,
            0xFF6600);
    }
}

void Bomb::virtDoUpdate(int iCurrentTime)
{
    if (m_finished) return;

    if (iCurrentTime - m_placeTime >= FUSE_MS)
    {
        m_pEngine->explodeAt(m_tileX, m_tileY, m_range, m_owner);
        setVisible(false);
        m_finished = true;
        return;
    }

    if (iCurrentTime - m_iLastFrameTime >= FRAME_MS)
    {
        m_iFrame = (m_iFrame + 1) % 3;
        m_iLastFrameTime = iCurrentTime;
        redrawDisplay();
    }
}

int Bomb::getRemainingFuseMs(int iCurrentTime) const
{
    int remaining = FUSE_MS - (iCurrentTime - m_placeTime);
    return remaining > 0 ? remaining : 0;
}
