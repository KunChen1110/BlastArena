#pragma once
#include "GameState.h"
#include "Scykc5TileManagerV2.h"
#include "Enemy.h"
#include "PowerUp.h"
#include "Bomb.h"
#include "SaveManager.h"
#include <vector>
#include <utility>
#include <algorithm>

class Player;
class Explosion;
class Scykc5Engine;

class PlayingState : public GameState
{
public:
    explicit PlayingState(bool loadFromSave = false);
    ~PlayingState();

    void onEnter(Scykc5Engine* engine) override;
    void onExit(Scykc5Engine* engine) override;
    void drawBackground(Scykc5Engine* engine) override;
    void drawHUD(Scykc5Engine* engine) override;
    void drawUnderneath(Scykc5Engine* engine) override;
    int  setupObjects(Scykc5Engine* engine) override;
    void onKeyDown(Scykc5Engine* engine, int iKeyCode) override;
    void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) override;
    void update(Scykc5Engine* engine, int iCurrentTime) override;

    // Game logic methods (called by Scykc5Engine forwards)
    void tryPlaceBomb(Scykc5Engine* engine, int tileX, int tileY);
    void explodeAt(Scykc5Engine* engine, int tileX, int tileY, int range = 1);
    void checkPlayerEnemyCollision(Scykc5Engine* engine);

    // Accessors
    Scykc5TileManagerV2* getTileManager() { return &m_oTiles; }
    Player* getPlayer() { return m_pPlayer; }

private:
    static const int UI_H = 80;
    static const int ROOM_MARGIN = 20;
    static const int COLS = 36;
    static const int ROWS = 20;
    static const int ROOM_LEFT = ROOM_MARGIN;
    static const int ROOM_TOP  = UI_H + ROOM_MARGIN;
    static const int ROOM_RIGHT = ROOM_LEFT + COLS * 35 - 1;
    static const int ROOM_BOTTOM = ROOM_TOP + ROWS * 35 - 1;

    Scykc5TileManagerV2 m_oTiles;
    Player*    m_pPlayer    = nullptr;
    Explosion* m_pExplosion = nullptr;

    std::vector<Enemy*>   m_pEnemies;
    std::vector<PowerUp*> m_pPowerUps;
    std::vector<Bomb*>    m_pActiveBombs;

    int  m_iStartTime = 0;
    bool m_bLoadFromSave = false;

    // Deferred transitions: set inside update/collision callbacks,
    // processed at the end of update() to avoid destroying state mid-loop
    bool m_bPendingLose = false;
    bool m_bPendingWin  = false;

    static const char* LEVEL[20];

    void setupTileMap(Scykc5Engine* engine);
    void killEnemy(Scykc5Engine* engine, Enemy* e);
    void spawnPowerUp(Scykc5Engine* engine, int tx, int ty, PowerUp::Type type);
    void collectPowerUp(Scykc5Engine* engine, PowerUp* pu);
    void checkPowerUpCollection(Scykc5Engine* engine);
    void cleanupFinishedBombs(Scykc5Engine* engine);
};
