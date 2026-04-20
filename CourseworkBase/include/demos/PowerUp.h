#pragma once
#include "DisplayableObject.h"
#include "SimpleImage.h"

class Scykc5Engine;
class Scykc5TileManagerV2;

class PowerUp : public DisplayableObject
{
public:
    enum Type { ExtraBomb = 0, SpeedBoost = 1 };

    PowerUp(Scykc5Engine* engine, Scykc5TileManagerV2* tiles, int tileX, int tileY, Type type);
    virtual ~PowerUp();

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    int  getTileX() const { return m_tileX; }
    int  getTileY() const { return m_tileY; }
    Type getType()  const { return m_type; }

    // Pixel centre for bounding-box overlap collision
    int getPixelCentreX() const { return m_iCurrentScreenX + m_iDrawWidth  / 2; }
    int getPixelCentreY() const { return m_iCurrentScreenY + m_iDrawHeight / 2; }

private:
    void changeTileToScreen();

    Scykc5Engine*        m_pEngine;
    Scykc5TileManagerV2* m_pTiles;
    int  m_tileX;
    int  m_tileY;
    Type m_type;

    SimpleImage m_oImage;
    int  m_iLastPulseTime;
    bool m_bPulseOn;
    static const int PULSE_MS = 300;
};
