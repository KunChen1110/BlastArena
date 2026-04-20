#include "header.h"
#include "PowerUp.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManagerV2.h"

PowerUp::PowerUp(Scykc5Engine* engine, Scykc5TileManagerV2* tiles, int tileX, int tileY, Type type)
    : DisplayableObject(0, 0, engine, 35, 35)
    , m_pEngine(engine)
    , m_pTiles(tiles)
    , m_tileX(tileX)
    , m_tileY(tileY)
    , m_type(type)
    , m_iLastPulseTime(0)
    , m_bPulseOn(true)
{
    m_oImage = ImageManager::loadImage(
        (type == ExtraBomb) ? "resources/powerup_bomb.png"
                            : "resources/powerup_speed.png",
        true);
    changeTileToScreen();
    setVisible(true);
}

PowerUp::~PowerUp()
{
}

void PowerUp::changeTileToScreen()
{
    m_iCurrentScreenX = m_pTiles->getScreenXForTileX(m_tileX);
    m_iCurrentScreenY = m_pTiles->getScreenYForTileY(m_tileY);
}

void PowerUp::virtDraw()
{
    if (!isVisible()) return;

    if (m_oImage.exists() && m_bPulseOn)
    {
        m_oImage.renderImageWithMask(
            m_pEngine->getForegroundSurface(),
            0, 0,
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight,
            0xFF00FF);
    }
    else if (!m_oImage.exists())
    {
        unsigned int color = (m_type == ExtraBomb) ? 0x00FF00 : 0x00AAFF;
        if (m_bPulseOn)
        {
            m_pEngine->drawForegroundRectangle(
                m_iCurrentScreenX, m_iCurrentScreenY,
                m_iCurrentScreenX + 34, m_iCurrentScreenY + 34, color);
            m_pEngine->drawForegroundRectangle(
                m_iCurrentScreenX + 3, m_iCurrentScreenY + 3,
                m_iCurrentScreenX + 31, m_iCurrentScreenY + 31, 0x000000);
        }
    }
}

void PowerUp::virtDoUpdate(int iCurrentTime)
{
    if (iCurrentTime - m_iLastPulseTime >= PULSE_MS)
    {
        m_bPulseOn = !m_bPulseOn;
        m_iLastPulseTime = iCurrentTime;
        redrawDisplay();
    }
}
