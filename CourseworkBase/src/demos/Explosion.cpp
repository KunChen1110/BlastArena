#include "header.h"
#include "Explosion.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

Explosion::Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0,0,pEngine,0,0,true)
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
{
    m_imgCenter.load("resources/explosion_center.png");
    m_imgUp.load("resources/explosion_up.png");
    m_imgDown.load("resources/explosion_down.png");
    m_imgLeft.load("resources/explosion_left.png");
    m_imgRight.load("resources/explosion_right.png");
    m_imgEndUp.load("resources/explosion_end_up.png");
    m_imgEndDown.load("resources/explosion_end_down.png");
    m_imgEndLeft.load("resources/explosion_end_left.png");
    m_imgEndRight.load("resources/explosion_end_right.png");
}

void Explosion::trigger(const std::vector<BlastTile>& blastTiles, int startTime)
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

    int tw = m_pTiles->getTileWidth();
    int th = m_pTiles->getTileHeight();

    // Calculate opacity: fade from 100% to 0% over EXPLOSION_MS
    int elapsed = m_pEngine->getModifiedTime() - m_startTime;
    int opacity = 100 - (elapsed * 100 / EXPLOSION_MS);
    if (opacity < 10) opacity = 10;

    for (int i = 0; i < (int)m_blastTiles.size(); i++)
    {
        const BlastTile& bt = m_blastTiles[i];
        int sx = m_pTiles->getScreenXForTileX(bt.x);
        int sy = m_pTiles->getScreenYForTileY(bt.y);

        const AlphaImage* img = NULL;
        switch (bt.type)
        {
            case BlastTile::CENTER:    img = &m_imgCenter;   break;
            case BlastTile::ARM_UP:    img = &m_imgUp;       break;
            case BlastTile::ARM_DOWN:  img = &m_imgDown;     break;
            case BlastTile::ARM_LEFT:  img = &m_imgLeft;     break;
            case BlastTile::ARM_RIGHT: img = &m_imgRight;    break;
            case BlastTile::END_UP:    img = &m_imgEndUp;    break;
            case BlastTile::END_DOWN:  img = &m_imgEndDown;  break;
            case BlastTile::END_LEFT:  img = &m_imgEndLeft;  break;
            case BlastTile::END_RIGHT: img = &m_imgEndRight; break;
        }

        if (img && img->exists())
        {
            img->render(
                m_pEngine->getForegroundSurface(),
                0, 0, img->getWidth(), img->getHeight(),
                sx, sy, tw, th, opacity);
        }
        else
        {
            unsigned int col = 0xFF6600;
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

    redrawDisplay();
}
