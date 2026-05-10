#include "header.h"
#include "PowerUp.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "GlowMapping.h"

PowerUp::PowerUp(Scykc5Engine* engine, Scykc5TileManager* tiles, int tileX, int tileY, Type type)
    : DisplayableObject(0, 0, engine, Scykc5TileManager::TILE_SIZE, Scykc5TileManager::TILE_SIZE)
    , m_pEngine(engine)
    , m_pTiles(tiles)
    , m_tileX(tileX)
    , m_tileY(tileY)
    , m_type(type)
{
    if (type == ExtraBomb)
        m_oImage.load("resources/game_powerup_bomb.png");
    else if (type == SpeedBoost)
        m_oImage.load("resources/game_powerup_speed.png");
    else
        m_oImage.load("resources/game_powerup_power.png");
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

    if (m_oImage.exists())
    {
        int pulse = 24 + (m_pEngine->getModifiedTime() / 120) % 18;
        GlowMapping mapping(pulse);
        m_oImage.renderWithMapping(
            m_pEngine->getForegroundSurface(),
            0, 0, m_oImage.getWidth(), m_oImage.getHeight(),
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight,
            &mapping);
    }
    else if (!m_oImage.exists())
    {
        unsigned int color = (m_type == ExtraBomb) ? 0x00FF00 : (m_type == SpeedBoost) ? 0x00AAFF : 0xFF8800;
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1, m_iCurrentScreenY + m_iDrawHeight - 1, color);
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX + 5, m_iCurrentScreenY + 5,
            m_iCurrentScreenX + m_iDrawWidth - 6, m_iCurrentScreenY + m_iDrawHeight - 6, 0x000000);
    }
}

void PowerUp::virtDoUpdate(int iCurrentTime)
{
    (void)iCurrentTime;
}

PixelRect PowerUp::getPickupRect() const
{
    PixelRect full = {
        (float)m_iCurrentScreenX,
        (float)m_iCurrentScreenY,
        (float)m_iDrawWidth,
        (float)m_iDrawHeight
    };
    return GameplayLogic::insetRect(full, 16.0f);
}
