#include "header.h"
#include "Explosion.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

//this file draw the blastTiles in black rectangle based on explodeAt() in Scykc5Engine
Explosion::Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0,0,pEngine,0,0,true)
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
{
}


void Explosion::trigger(const std::vector<std::pair<int,int>>& blastTiles, int startTime)
{
    m_blastTiles = blastTiles;
    m_startTime = startTime;
    setVisible(true);
    m_active = true;
    redrawDisplay();
}

void Explosion::virtDraw()
{
    if (!isVisible()) return;

    //draw black rectangle if the tile is exploded
    for (const auto& p : m_blastTiles)
    {
        int explodeTileX =p.first;
        int explodeTileY =p.second;
        
        int explodeScreenX = m_pTiles->getScreenXForTileX(explodeTileX);
        int explodeScreenY = m_pTiles->getScreenYForTileY(explodeTileY);
        int x2 = explodeScreenX + m_pTiles->getTileWidth() - 1;
        int y2 = explodeScreenY + m_pTiles->getTileHeight() - 1;

        getEngine()->drawForegroundRectangle(explodeScreenX, explodeScreenY, x2, y2, 0x000000);
    }
}

//the explosion will last 250ms, after that, the black rectangles will disapear
void Explosion::virtDoUpdate(int iCurrentTime)
{
    if (!m_active) return;

    if (iCurrentTime - m_startTime >= EXPLOSION_MS) {
        setVisible(false);
        m_active = false;
    }
    redrawDisplay();
}
