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

    unsigned int color = (m_type == ExtraBomb) ? 0x00FF00 : 0x00AAFF;

    if (m_bPulseOn)
    {
        // Bright outer border
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX,
            m_iCurrentScreenY,
            m_iCurrentScreenX + 34,
            m_iCurrentScreenY + 34,
            color);
        // Black inner border to create ring effect
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX + 3,
            m_iCurrentScreenY + 3,
            m_iCurrentScreenX + 31,
            m_iCurrentScreenY + 31,
            0x000000);
    }
    // When pulse is off, nothing is drawn (dark phase of the pulse)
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
