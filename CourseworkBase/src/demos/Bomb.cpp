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
    , m_pulseAnim(200)
    , m_finished(false)
{
    const std::string paths[3] = {
        "resources/bomb1.png",
        "resources/bomb2.png",
        "resources/bomb3.png"
    };
    m_pulseAnim.loadFrames(paths);

    m_placeTime = pEngine->getModifiedTime();
    changeTileToScreen();
    setVisible(true);
}

void Bomb::changeTileToScreen()
{
    m_iCurrentScreenX = m_pTiles->getScreenXForTileX(m_tileX);
    m_iCurrentScreenY = m_pTiles->getScreenYForTileY(m_tileY);
}

// Fallback colors for when sprites are absent
static const unsigned int BOMB_PULSE_COLORS[3] = { 0x2F4F4F, 0x708090, 0x2F4F4F };

void Bomb::virtDraw()
{
    if (!isVisible()) return;

    if (m_pulseAnim.isLoaded())
    {
        m_pulseAnim.currentFrame().renderImageWithMask(
            m_pEngine->getForegroundSurface(),
            0, 0,
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight,
            0xFF00FF);
    }
    else
    {
        unsigned int col = BOMB_PULSE_COLORS[m_pulseAnim.currentIndex()];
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

    if (iCurrentTime - m_placeTime >= BOMB_FUSE_MS)
    {
        m_pEngine->explodeAt(m_tileX, m_tileY, m_range);
        setVisible(false);
        m_finished = true;
        return;
    }

    if (m_pulseAnim.update(iCurrentTime))
        redrawDisplay();
}

