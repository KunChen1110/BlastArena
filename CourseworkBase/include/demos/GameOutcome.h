#pragma once

enum class LoseCause
{
    Enemy,
    Self
};

enum class BombOwner
{
    Player,
    Enemy
};

struct LoseSummary
{
    LoseCause cause = LoseCause::Self;
    int elapsedSeconds = 0;
    int enemiesDefeated = 0;
    int totalEnemies = 3;
    int cratesDestroyed = 0;
};
