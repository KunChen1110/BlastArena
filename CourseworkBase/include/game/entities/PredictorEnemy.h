#pragma once
#include "Enemy.h"
#include <vector>
#include <utility>

class PredictorEnemy : public Enemy
{
public:
    PredictorEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                   int startTileX, int startTileY, const char* spritePath = "resources/game_enemy_3_sheet.png");
    virtual ~PredictorEnemy() {}

    void virtDoUpdate(int iCurrentTime) override;
    unsigned int getColor() const override { return 0xCC0000; } // dark red

private:
    int m_lastObsPlayerX;
    int m_lastObsPlayerY;
    int m_playerVX;
    int m_playerVY;
};
