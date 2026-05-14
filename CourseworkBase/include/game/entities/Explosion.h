#pragma once
#include "DisplayableObject.h"
#include "AlphaImage.h"
#include <vector>

class Scykc5Engine;
class Scykc5TileManager;
class Player;

struct BlastTile
{
    int x, y;
    enum Type {
        CENTER,
        ARM_UP, ARM_DOWN, ARM_LEFT, ARM_RIGHT,
        END_UP, END_DOWN, END_LEFT, END_RIGHT
    } type;
};

class Explosion : public DisplayableObject
{
public:
    Explosion(Scykc5Engine* pEngine, Scykc5TileManager* pTiles);

    void virtDraw() override;
    void virtDoUpdate(int iCurrentTime) override;

    void trigger(const std::vector<BlastTile>& blastTiles, int startTime);
    bool playerPixelOverlapsBlast(const Player& player, const std::vector<BlastTile>& blastTiles) const;

private:
    struct ActiveBurst
    {
        std::vector<BlastTile> tiles;
        int startTime;
    };

    Scykc5Engine* m_pEngine;
    Scykc5TileManager* m_pTiles;

    static const int EXPLOSION_MS = 600;

    // 9 directional RGBA images
    AlphaImage m_imgCenter;
    AlphaImage m_imgUp, m_imgDown, m_imgLeft, m_imgRight;
    AlphaImage m_imgEndUp, m_imgEndDown, m_imgEndLeft, m_imgEndRight;

    std::vector<ActiveBurst> m_activeBursts;
    bool m_active = false;

    void pruneExpiredBursts(int currentTime);
    const AlphaImage* imageForType(BlastTile::Type type) const;
};
