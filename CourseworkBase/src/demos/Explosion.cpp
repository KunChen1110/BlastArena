#include "header.h"
#include "Explosion.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

// 8-frame fallback colors: white → yellow → orange → red → dark-red → black
static const unsigned int BLAST_COLORS[8] = {
    0xFFFFFF, 0xFFFF00, 0xFF8800, 0xFF3300, 0xFF1100, 0x881100, 0x440000, 0x110000
};

Explosion::Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0,0,pEngine,0,0,true)
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_blastAnim(60)
{
    const std::string paths[8] = {
        "resources/boom_0.png", "resources/boom_1.png",
        "resources/boom_2.png", "resources/boom_3.png",
        "resources/boom_4.png", "resources/boom_5.png",
        "resources/boom_6.png", "resources/boom_7.png"
    };
    m_blastAnim.loadFrames(paths);
}


void Explosion::trigger(const std::vector<std::pair<int,int>>& blastTiles, int startTime)
{
    m_blastTiles = blastTiles;
    m_startTime = startTime;
    m_blastAnim.reset(startTime);
    setVisible(true);
    m_active = true;
    redrawDisplay();
}

void Explosion::virtDraw()
{
    if (!isVisible()) return;

    int tw = m_pTiles->getTileWidth();
    int th = m_pTiles->getTileHeight();

    for (const auto& p : m_blastTiles)
    {
        int sx = m_pTiles->getScreenXForTileX(p.first);
        int sy = m_pTiles->getScreenYForTileY(p.second);
        if (m_blastAnim.isLoaded())
        {
            m_blastAnim.currentFrame().renderImageWithMask(
                getEngine()->getForegroundSurface(),
                0, 0, sx, sy, tw, th,
                0xFF00FF);
        }
        else
        {
            unsigned int col = BLAST_COLORS[m_blastAnim.currentIndex()];
            getEngine()->drawForegroundRectangle(sx, sy, sx + tw - 1, sy + th - 1, col);
        }
    }
}

void Explosion::virtDoUpdate(int iCurrentTime)
{
    if (!m_active) return;

    if (iCurrentTime - m_startTime >= EXPLOSION_MS)
    {
        setVisible(false);
        m_active = false;
        redrawDisplay();
        return;
    }

    if (m_blastAnim.update(iCurrentTime))
        redrawDisplay();
}
