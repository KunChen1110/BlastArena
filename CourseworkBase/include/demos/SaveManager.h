#pragma once
#include <string>
#include <vector>

// ── Data structures ──────────────────────────────────────────────────────────

struct ScoreEntry
{
    std::string name;
    int         score;
};

// Binary game snapshot stored to / loaded from disk.
// Enough data to reconstruct the exact mid-game state.
struct GameSnapshot
{
    int version;

    int playerTileX;
    int playerTileY;
    int playerScreenX;
    int playerScreenY;
    bool playerMoving;
    int playerBombCount;
    int playerBombRange;
    int playerHealth;

    int tiles[18 * 10];   // full tile map

    int enemyCount;
    struct EnemyData
    {
        int  type;   // 0=Random 1=Chaser 2=Predictor
        int  tileX;
        int  tileY;
        int  targetTileX;
        int  targetTileY;
        int  screenX;
        int  screenY;
        bool moving;
        bool alive;
        int  health;
    } enemies[3];

    int bombCount;
    struct BombData
    {
        int tileX;
        int tileY;
        int range;
        int owner;
        int remainingFuseMs;
    } bombs[16];

    int powerUpCount;
    struct PowerUpData
    {
        int tileX;
        int tileY;
        int type;
    } powerUps[32];

    int score;
    int startTimeOffset;  // ms elapsed when saved
    bool switchActivated;
    int gameMode;
    int fogRevealRadiusTiles;
};

// ── SaveManager ───────────────────────────────────────────────────────────────

// Static-only utility class: all methods are static, no instances needed.
class SaveManager
{
public:
    static const int SNAPSHOT_VERSION = 7;
    // ── High scores (text format) ──────────────────────────────────────────
    static bool saveHighScores(const std::string& path,
                               const std::vector<ScoreEntry>& scores);
    static std::vector<ScoreEntry> loadHighScores(const std::string& path);
    static void addHighScore(const std::string& path,
                             const std::string& name, int score);

    // ── Level (text map format, same as LEVEL[] literal) ──────────────────
    static bool saveLevel(const std::string& path,
                          const int tiles[18 * 10]);
    static bool loadLevel(const std::string& path,
                          int tiles[18 * 10]);

    // ── Full game state (binary format) ───────────────────────────────────
    static bool saveGameState(const std::string& path,
                              const GameSnapshot& snap);
    static bool loadGameState(const std::string& path,
                              GameSnapshot& snap);

    // Canonical paths
    static const char* HIGHSCORE_PATH;
    static const char* SAVE_PATH;

private:
    SaveManager() = delete;
};
