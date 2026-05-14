#pragma once
#include "GameState.h"
#include "Scykc5TileManager.h"
#include "Enemy.h"
#include "PowerUp.h"
#include "Bomb.h"
#include "SaveManager.h"
#include "AlphaImage.h"
#include "LoseState.h"
#include "GameMode.h"
#include <vector>
#include <utility>
#include <algorithm>

class Player;
class Explosion;
class Scykc5Engine;

class PlayingState : public GameState
{
public:
    explicit PlayingState(bool loadFromSave = false, GameModeConfig modeConfig = getGameModeConfig(GameMode::Hard));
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
    PlayingState* asPlayingState() override { return this; }

    // Game logic methods (called by Scykc5Engine forwards)
    void tryPlaceBomb(Scykc5Engine* engine, int tileX, int tileY);
    void explodeAt(Scykc5Engine* engine, int tileX, int tileY, int range = 1, BombOwner owner = BombOwner::Player);
    void checkPlayerEnemyCollision(Scykc5Engine* engine);
    void enemyPlaceBomb(Scykc5Engine* engine, int tileX, int tileY, int range);
    void checkEnemyPowerUpCollection(Scykc5Engine* engine);
    bool tileBlocksPlayer(int tileX, int tileY) const;

    // Bomb info for AI queries (BombInfo defined in Enemy.h)
    std::vector<BombInfo> getActiveBombInfo(int iCurrentTime) const;

    // Accessors
    Scykc5TileManager* getTileManager() { return &m_oTiles; }
    Player* getPlayer() { return m_pPlayer; }

private:
    static const int UI_H = 80;
    static const int ROOM_MARGIN = 20;
    static const int COLS = 18;
    static const int ROWS = 10;
    static const int ROOM_LEFT = ROOM_MARGIN;
    static const int ROOM_TOP  = UI_H + ROOM_MARGIN;
    static const int ROOM_RIGHT = ROOM_LEFT + COLS * 70 - 1;
    static const int ROOM_BOTTOM = ROOM_TOP + ROWS * 70 - 1;

    Scykc5TileManager m_oTiles;
    Player*    m_pPlayer    = nullptr;
    Explosion* m_pExplosion = nullptr;

    std::vector<Enemy*>   m_pEnemies;
    std::vector<PowerUp*> m_pPowerUps;
    std::vector<Bomb*>    m_pActiveBombs;
    std::vector<Bomb*>    m_pPlayerBombs;

    int  m_iStartTime = 0;
    bool m_bLoadFromSave = false;
    bool m_bHasLoadedSnapshot = false;
    GameSnapshot m_loadedSnapshot;
    AlphaImage m_imgHudPlayer;
    AlphaImage m_imgHudBomb;
    AlphaImage m_imgHudHeart;
    AlphaImage m_imgHudTimer;
    AlphaImage m_imgHudEnemy;
    GameModeConfig m_modeConfig;
    int m_iFogRevealRadiusTiles = 0;
    bool m_bSwitchActivated = false;

    // Deferred transitions: set inside update/collision callbacks,
    // processed at the end of update() to avoid destroying state mid-loop
    bool m_bPendingLose = false;
    bool m_bPendingWin  = false;
    LoseCause m_pendingLoseCause = LoseCause::Self;
    int m_iCratesDestroyed = 0;
    int m_iSaveMessageUntil = 0;

    static const char* LEVEL[10];

    void setupTileMap(Scykc5Engine* engine);
    void killEnemy(Scykc5Engine* engine, Enemy* e);
    void spawnPowerUp(Scykc5Engine* engine, int tx, int ty, PowerUp::Type type);
    void collectPowerUp(Scykc5Engine* engine, PowerUp* pu);
    void checkPowerUpCollection(Scykc5Engine* engine);
    void cleanupFinishedBombs(Scykc5Engine* engine);
    void refreshActorDrawOrder(Scykc5Engine* engine);
    LoseSummary buildLoseSummary(Scykc5Engine* engine) const;
    WinSummary buildWinSummary(Scykc5Engine* engine) const;
    void drawFogOverlay(Scykc5Engine* engine);
    Enemy* createEnemyForMode(Scykc5Engine* engine, EnemyArchetype type, EnemySkin skin, int startTileX, int startTileY);
    EnemyArchetype enemyTypeFromSnapshot(int type) const;
    const char* spritePathForSkin(EnemySkin skin) const;
};
