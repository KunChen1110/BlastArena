#pragma once

#include <cstdlib>
#include "GameplayLogic.h"

enum class GameMode
{
    Easy,
    Hard,
    ExtremeFog
};

enum class EnemyArchetype
{
    Random,
    Chaser,
    Predictor
};

enum class EnemySkin
{
    EnemyOne,
    EnemyTwo,
    EnemyThree
};

struct GameModeConfig
{
    GameMode mode;
    const char* name;
    int bombFuseMs;
    int powerUpDropPercent;
    int extraBombShare;
    int speedShare;
    int powerShare;
    bool fogEnabled;
    int fogRevealRadiusTiles;
    int playerStartBombCount;
    int playerStartBombRange;
    bool enemyPowerUpsEnabled;
    int enemySpeedPercent;
    int enemyBombCooldownPercent;
    EnemyArchetype enemyType0;
    EnemyArchetype enemyType1;
    EnemyArchetype enemyType2;
    EnemySkin enemySkin0;
    EnemySkin enemySkin1;
    EnemySkin enemySkin2;
};

inline GameModeConfig getGameModeConfig(GameMode mode)
{
    switch (mode)
    {
        case GameMode::Easy:
            return GameModeConfig{
                GameMode::Easy,
                "EASY MODE",
                2500,
                50,
                22,
                14,
                14,
                false,
                0,
                2,
                1,
                false,
                80,
                150,
                EnemyArchetype::Random,
                EnemyArchetype::Chaser,
                EnemyArchetype::Random,
                EnemySkin::EnemyOne,
                EnemySkin::EnemyTwo,
                EnemySkin::EnemyThree
            };
        case GameMode::ExtremeFog:
            return GameModeConfig{
                GameMode::ExtremeFog,
                "EXTREME FOG MODE",
                2500,
                50,
                22,
                14,
                14,
                true,
                2,
                1,
                1,
                true,
                100,
                100,
                EnemyArchetype::Random,
                EnemyArchetype::Chaser,
                EnemyArchetype::Predictor,
                EnemySkin::EnemyOne,
                EnemySkin::EnemyTwo,
                EnemySkin::EnemyThree
            };
        case GameMode::Hard:
        default:
            return GameModeConfig{
                GameMode::Hard,
                "HARD MODE",
                2500,
                50,
                22,
                14,
                14,
                false,
                0,
                1,
                1,
                true,
                100,
                100,
                EnemyArchetype::Random,
                EnemyArchetype::Chaser,
                EnemyArchetype::Predictor,
                EnemySkin::EnemyOne,
                EnemySkin::EnemyTwo,
                EnemySkin::EnemyThree
            };
    }
}

inline bool isTileVisibleInFog(GridPos playerTile, GridPos tile, int radiusTiles)
{
    int dx = playerTile.x - tile.x;
    int dy = playerTile.y - tile.y;
    return dx * dx + dy * dy <= radiusTiles * radiusTiles;
}

inline int fogRadiusAfterEnemyKill(const GameModeConfig& config, int currentRadiusTiles)
{
    if (!config.fogEnabled)
        return config.fogRevealRadiusTiles;
    return currentRadiusTiles + 1;
}
