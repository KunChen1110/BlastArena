#include "header.h"
#include "Explosion.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "Player.h"
#include "GameplayLogic.h"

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
    pruneExpiredBursts(startTime);
    ActiveBurst burst;
    burst.tiles = blastTiles;
    burst.startTime = startTime;
    m_activeBursts.push_back(burst);
    setVisible(true);
    m_active = true;
    redrawDisplay();
}

void Explosion::virtDraw()
{
    if (!isVisible()) return;

    int tw = m_pTiles->getTileWidth();
    int th = m_pTiles->getTileHeight();

    int currentTime = m_pEngine->getModifiedTime();

    for (int burstIndex = 0; burstIndex < (int)m_activeBursts.size(); ++burstIndex)
    {
        const ActiveBurst& burst = m_activeBursts[burstIndex];
        int elapsed = currentTime - burst.startTime;
        if (elapsed >= EXPLOSION_MS)
            continue;

        // Each overlapping explosion fades independently, so adjacent bombs
        // can visibly stack instead of replacing the previous blast.
        int opacity = 100 - (elapsed * 100 / EXPLOSION_MS);
        if (opacity < 10) opacity = 10;

        for (int i = 0; i < (int)burst.tiles.size(); i++)
        {
            const BlastTile& bt = burst.tiles[i];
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
}

const AlphaImage* Explosion::imageForType(BlastTile::Type type) const
{
    switch (type)
    {
        case BlastTile::CENTER:    return &m_imgCenter;
        case BlastTile::ARM_UP:    return &m_imgUp;
        case BlastTile::ARM_DOWN:  return &m_imgDown;
        case BlastTile::ARM_LEFT:  return &m_imgLeft;
        case BlastTile::ARM_RIGHT: return &m_imgRight;
        case BlastTile::END_UP:    return &m_imgEndUp;
        case BlastTile::END_DOWN:  return &m_imgEndDown;
        case BlastTile::END_LEFT:  return &m_imgEndLeft;
        case BlastTile::END_RIGHT: return &m_imgEndRight;
    }
    return NULL;
}

bool Explosion::playerPixelOverlapsBlast(const Player& player, const std::vector<BlastTile>& blastTiles) const
{
    PixelRect playerRect = player.getBoundsRect();
    int tw = m_pTiles->getTileWidth();
    int th = m_pTiles->getTileHeight();

    for (int i = 0; i < (int)blastTiles.size(); ++i)
    {
        const BlastTile& bt = blastTiles[i];
        int sx = m_pTiles->getScreenXForTileX(bt.x);
        int sy = m_pTiles->getScreenYForTileY(bt.y);
        PixelRect blastRect = { (float)sx, (float)sy, (float)tw, (float)th };
        if (!GameplayLogic::rectsOverlap(playerRect, blastRect))
            continue;

        const AlphaImage* img = imageForType(bt.type);
        int x1 = std::max((int)playerRect.x, sx);
        int y1 = std::max((int)playerRect.y, sy);
        int x2 = std::min((int)(playerRect.x + playerRect.w), sx + tw);
        int y2 = std::min((int)(playerRect.y + playerRect.h), sy + th);

        for (int y = y1; y < y2; ++y)
        {
            for (int x = x1; x < x2; ++x)
            {
                bool blastVisible = !img || !img->exists()
                    || img->hasVisiblePixelAtRenderedOffset(x - sx, y - sy, tw, th);
                if (blastVisible && player.hasVisiblePixelAtScreen(x, y))
                    return true;
            }
        }
    }
    return false;
}

void Explosion::virtDoUpdate(int iCurrentTime)
{
    if (!m_active) return;

    pruneExpiredBursts(iCurrentTime);
    if (m_activeBursts.empty())
    {
        setVisible(false);
        m_active = false;
        redrawDisplay();
        return;
    }

    redrawDisplay();
}

void Explosion::pruneExpiredBursts(int currentTime)
{
    std::vector<ActiveBurst> stillActive;
    for (int i = 0; i < (int)m_activeBursts.size(); ++i)
        if (currentTime - m_activeBursts[i].startTime < EXPLOSION_MS)
            stillActive.push_back(m_activeBursts[i]);
    m_activeBursts.swap(stillActive);
}
