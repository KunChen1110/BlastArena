#pragma once
#include "Enemy.h"
#include <vector>
#include <utility>

class ChaserEnemy : public Enemy
{
public:
    ChaserEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                int startTileX, int startTileY, const char* spritePath = "resources/game_enemy_2_sheet.png");
    virtual ~ChaserEnemy() {}

    void virtDoUpdate(int iCurrentTime) override;
    unsigned int getColor() const override { return 0xFF4500; } // orange-red

private:
    std::vector<std::pair<int,int>> m_cachedPath;
    int m_lastPlayerTileX;
    int m_lastPlayerTileY;
};
