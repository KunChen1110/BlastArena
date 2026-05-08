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

struct WinSummary
{
    int elapsedSeconds = 0;
    int enemiesDefeated = 0;
    int totalEnemies = 3;
    int playerHealth = 0;
    int maxHealth = 3;
    int cratesDestroyed = 0;
    int score = 0;
};
