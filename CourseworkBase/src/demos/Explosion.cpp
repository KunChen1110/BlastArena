#include "header.h"
#include "Explosion.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

// 6-frame blast: white → yellow → orange → red → dark-red → black
static const unsigned int BLAST_COLORS[6] = {
    0xFFFFFF, 0xFFFF00, 0xFF8800, 0xFF3300, 0x881100, 0x220000
};

Explosion::Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0,0,pEngine,0,0,true)
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_blastAnim(60)
{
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

    unsigned int col = BLAST_COLORS[m_blastAnim.currentIndex()];

    for (const auto& p : m_blastTiles)
    {
        int sx = m_pTiles->getScreenXForTileX(p.first);
        int sy = m_pTiles->getScreenYForTileY(p.second);
        int x2 = sx + m_pTiles->getTileWidth()  - 1;
        int y2 = sy + m_pTiles->getTileHeight() - 1;
        getEngine()->drawForegroundRectangle(sx, sy, x2, y2, col);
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
