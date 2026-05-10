#pragma once
#include "Enemy.h"

class RandomEnemy : public Enemy
{
public:
    RandomEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                int startTileX, int startTileY, const char* spritePath = "resources/game_enemy_1_sheet.png");
    virtual ~RandomEnemy() {}

    void virtDoUpdate(int iCurrentTime) override;
    unsigned int getColor() const override { return 0xFF8C00; } // dark orange
};
