#include "header.h"
#include "PowerUp.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"

PowerUp::PowerUp(Scykc5Engine* engine, Scykc5TileManager* tiles, int tileX, int tileY, Type type)
    : DisplayableObject(0, 0, engine, Scykc5TileManager::TILE_SIZE, Scykc5TileManager::TILE_SIZE)
    , m_pEngine(engine)
    , m_pTiles(tiles)
    , m_tileX(tileX)
    , m_tileY(tileY)
    , m_type(type)
    , m_iLastPulseTime(0)
    , m_bPulseOn(true)
{
    if (type == ExtraBomb)
        m_oImage.load("resources/powerup_bomb.png");
    else if (type == SpeedBoost)
        m_oImage.load("resources/powerup_speed.png");
    else
        m_oImage.load("resources/powerup_power.png");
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
        m_oImage.render(
            m_pEngine->getForegroundSurface(),
            0, 0, m_oImage.getWidth(), m_oImage.getHeight(),
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight);
    }
    else if (!m_oImage.exists())
    {
        unsigned int color = (m_type == ExtraBomb) ? 0x00FF00 : (m_type == SpeedBoost) ? 0x00AAFF : 0xFF8800;
        if (m_bPulseOn)
        {
            m_pEngine->drawForegroundRectangle(
                m_iCurrentScreenX, m_iCurrentScreenY,
                m_iCurrentScreenX + m_iDrawWidth - 1, m_iCurrentScreenY + m_iDrawHeight - 1, color);
            m_pEngine->drawForegroundRectangle(
                m_iCurrentScreenX + 5, m_iCurrentScreenY + 5,
                m_iCurrentScreenX + m_iDrawWidth - 6, m_iCurrentScreenY + m_iDrawHeight - 6, 0x000000);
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
