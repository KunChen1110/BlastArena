#include "header.h"
#include "PlayingState.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include "Explosion.h"
#include "PowerUp.h"
#include "RandomEnemy.h"
#include "ChaserEnemy.h"
#include "PredictorEnemy.h"
#include "SaveManager.h"
#include "GameplayLogic.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <string>

const int PlayingState::UI_H;
const int PlayingState::ROOM_MARGIN;
const int PlayingState::COLS;
const int PlayingState::ROWS;
const int PlayingState::ROOM_LEFT;
const int PlayingState::ROOM_TOP;
const int PlayingState::ROOM_RIGHT;
const int PlayingState::ROOM_BOTTOM;

const char* PlayingState::LEVEL[10] =
{
    "##################",
    "#..****.*..D.*...#",
    "#.#*#*#*#*#.#*#*.#",
    "#**..***.*.D**...#",
    "#.#*#S#*#*#.#*#*.#",
    "#***..**.*.D...**#",
    "#.#*#*#*#*#.#*#*.#",
    "#.*.**..*..D..*..#",
    "#..*..#.*..#.....#",
    "##################"
};

namespace
{
    void drawHeart(Scykc5Engine* engine, int x, int y, int size, bool filled)
    {
        unsigned int dark = filled ? 0x6d130f : 0x2b2422;
        unsigned int mid = filled ? 0xb92622 : 0x4b3b37;
        unsigned int light = filled ? 0xff5b47 : 0x77635c;
        int half = size / 2;
        engine->drawForegroundOval(x, y, x + half, y + half, dark);
        engine->drawForegroundOval(x + half - 2, y, x + size - 2, y + half, dark);
        engine->drawForegroundTriangle(
            x + 1, y + half / 2,
            x + size - 1, y + half / 2,
            x + size / 2, y + size,
            dark);
        engine->drawForegroundOval(x + 3, y + 3, x + half - 1, y + half, mid);
        engine->drawForegroundOval(x + half + 1, y + 3, x + size - 5, y + half, mid);
        engine->drawForegroundTriangle(
            x + 5, y + half / 2 + 2,
            x + size - 6, y + half / 2 + 2,
            x + size / 2, y + size - 6,
            mid);
        engine->drawForegroundOval(x + 8, y + 5, x + 16, y + 12, light);
    }

    void drawMiniBomb(Scykc5Engine* engine, int x, int y)
    {
        engine->drawForegroundOval(x + 3, y + 13, x + 47, y + 57, 0x0c1217);
        engine->drawForegroundOval(x + 8, y + 18, x + 42, y + 52, 0x26323a);
        engine->drawForegroundOval(x + 17, y + 5, x + 31, y + 20, 0x111820);
        engine->drawForegroundThickLine(x + 26, y + 6, x + 36, y, 0x8b5a19, 4);
        engine->drawForegroundOval(x + 34, y - 4, x + 43, y + 5, 0xff9d1c);
    }

    void drawStopwatch(Scykc5Engine* engine, int x, int y)
    {
        engine->drawForegroundOval(x, y + 8, x + 48, y + 56, 0x7b4a08);
        engine->drawForegroundOval(x + 7, y + 15, x + 41, y + 49, 0xdacfb5);
        engine->drawForegroundRectangle(x + 19, y, x + 29, y + 11, 0xb87a16);
        engine->drawForegroundRectangle(x + 15, y + 2, x + 33, y + 8, 0x6d4208);
        engine->drawForegroundThickLine(x + 24, y + 32, x + 24, y + 20, 0x33312b, 3);
        engine->drawForegroundThickLine(x + 24, y + 32, x + 34, y + 32, 0x33312b, 3);
    }

    void drawSkull(Scykc5Engine* engine, int x, int y)
    {
        engine->drawForegroundOval(x, y, x + 42, y + 38, 0xd1c0a0);
        engine->drawForegroundRectangle(x + 9, y + 28, x + 34, y + 48, 0xd1c0a0);
        engine->drawForegroundOval(x + 8, y + 14, x + 19, y + 25, 0x111111);
        engine->drawForegroundOval(x + 25, y + 14, x + 36, y + 25, 0x111111);
        engine->drawForegroundTriangle(x + 21, y + 24, x + 15, y + 35, x + 27, y + 35, 0x6c5b49);
        engine->drawForegroundRectangle(x + 12, y + 39, x + 16, y + 48, 0x574b3f);
        engine->drawForegroundRectangle(x + 27, y + 39, x + 31, y + 48, 0x574b3f);
    }

    void drawHudPanel(Scykc5Engine* engine, int x1, int y1, int x2, int y2)
    {
        engine->drawForegroundRectangle(x1 + 12, y1, x2 - 12, y2, 0x11181c);
        engine->drawForegroundRectangle(x1, y1 + 12, x2, y2 - 12, 0x11181c);
        engine->drawForegroundPolygon(
            x1 + 12, y1, x2 - 12, y1,
            x2, y1 + 12, x2, y2 - 12,
            x2 - 12, y2, x1 + 12, y2,
            x1, y2 - 12, x1, y1 + 12,
            0x11181c);
        engine->drawForegroundThickLine(x1 + 14, y1 + 5, x2 - 14, y1 + 5, 0x2a3338, 4);
        engine->drawForegroundThickLine(x1 + 14, y2 - 5, x2 - 14, y2 - 5, 0x030607, 4);
        engine->drawForegroundThickLine(x1 + 6, y1 + 14, x1 + 6, y2 - 14, 0x2a3338, 4);
        engine->drawForegroundThickLine(x2 - 6, y1 + 14, x2 - 6, y2 - 14, 0x030607, 4);
    }
}

PlayingState::PlayingState(bool loadFromSave, GameModeConfig modeConfig)
    : m_bLoadFromSave(loadFromSave)
    , m_modeConfig(modeConfig)
{
}

PlayingState::~PlayingState()
{
}

void PlayingState::onEnter(Scykc5Engine* engine)
{
    m_iStartTime = engine->getModifiedTime();
    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);
    m_bHasLoadedSnapshot = false;
    m_bSwitchActivated = false;
    m_iFogRevealRadiusTiles = m_modeConfig.fogRevealRadiusTiles;
    m_imgHudPlayer.load("resources/hud_player.png");
    m_imgHudBomb.load("resources/hud_bomb.png");
    m_imgHudHeart.load("resources/hud_heart.png");
    m_imgHudTimer.load("resources/hud_timer.png");
    m_imgHudEnemy.load("resources/hud_enemy.png");

    if (m_bLoadFromSave)
    {
        GameSnapshot snap;
        if (SaveManager::loadGameState(SaveManager::SAVE_PATH, snap))
        {
            m_modeConfig = getGameModeConfig((GameMode)snap.gameMode);
            m_iFogRevealRadiusTiles = snap.fogRevealRadiusTiles;
            m_loadedSnapshot = snap;
            m_bHasLoadedSnapshot = true;
            for (int y = 0; y < ROWS; y++)
                for (int x = 0; x < COLS; x++)
                    m_oTiles.setMapValue(x, y, snap.tiles[y * COLS + x]);
            engine->setScore(snap.score);
            m_iStartTime = engine->getModifiedTime() - snap.startTimeOffset;
            return;
        }
    }

    // Default: initialize from hardcoded LEVEL array
    for (int y = 0; y < ROWS; y++)
    {
        for (int x = 0; x < COLS; x++)
        {
            char c = LEVEL[y][x];
            int value = 0;
            if (c == '#') {
                bool isBorder = (x == 0 || x == COLS-1 || y == 0 || y == ROWS-1);
                value = isBorder ? Scykc5TileManager::wall : Scykc5TileManager::stone;
            }
            else if (c == '*') value = Scykc5TileManager::fence;
            else if (c == 'S') value = Scykc5TileManager::switch_tile;
            else if (c == 'D') value = Scykc5TileManager::door_tile;
            else value = 0;
            m_oTiles.setMapValue(x, y, value);
        }
    }
}

void PlayingState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void PlayingState::setupTileMap(Scykc5Engine* engine)
{
    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);

    for (int y = 0; y < ROWS; y++)
    {
        for (int x = 0; x < COLS; x++)
        {
            char c = LEVEL[y][x];
            int value = 0;
            if (c == '#') {
                bool isBorder = (x == 0 || x == COLS-1 || y == 0 || y == ROWS-1);
                value = isBorder ? Scykc5TileManager::wall : Scykc5TileManager::stone;
            }
            else if (c == '*') value = Scykc5TileManager::fence;
            else if (c == 'S') value = Scykc5TileManager::switch_tile;
            else if (c == 'D') value = Scykc5TileManager::door_tile;
            else value = 0;
            m_oTiles.setMapValue(x, y, value);
        }
    }
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
}

void PlayingState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x07100e);

    engine->drawBackgroundRectangle(0, 0, engine->getWindowWidth() - 1, UI_H + ROOM_MARGIN, 0x010607);
    engine->drawBackgroundRectangle(0, UI_H + ROOM_MARGIN - 18, engine->getWindowWidth() - 1, UI_H + ROOM_MARGIN, 0x07140e);

    // Draw room
    engine->drawBackgroundRectangle(ROOM_LEFT, ROOM_TOP, ROOM_RIGHT, ROOM_BOTTOM, 0x06100d);

    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());

    engine->drawBackgroundRectangle(0, 0, engine->getWindowWidth() - 1, 8, 0x000000);
    engine->drawBackgroundRectangle(0, engine->getWindowHeight() - 16, engine->getWindowWidth() - 1, engine->getWindowHeight() - 1, 0x020706);
    engine->drawBackgroundRectangle(0, 0, 16, engine->getWindowHeight() - 1, 0x020706);
    engine->drawBackgroundRectangle(engine->getWindowWidth() - 16, 0, engine->getWindowWidth() - 1, engine->getWindowHeight() - 1, 0x020706);
}

void PlayingState::drawHUD(Scykc5Engine* engine)
{
    Font* hudFont = engine->getFont("resources/Cornerstone Regular.ttf", 38);
    char buf[64];

    if (m_imgHudPlayer.exists())
        m_imgHudPlayer.render(engine->getForegroundSurface(), 455, 83, 586, 792, 38, 14, 52, 70);
    else
        engine->drawForegroundOval(38, 18, 98, 78, 0xd33a1e);

    int hp = m_pPlayer
        ? GameplayLogic::visibleHeartCount(m_pPlayer->getHealth(), m_pPlayer->getMaxHealth())
        : 0;
    for (int i = 0; i < 3; ++i)
    {
        if (m_imgHudHeart.exists() && i < hp)
            m_imgHudHeart.render(engine->getForegroundSurface(), 501, 237, 534, 489, 126 + i * 42, 34, 38, 35);
        else
            drawHeart(engine, 126 + i * 42, 35, 34, i < hp);
    }

    if (m_imgHudBomb.exists())
        m_imgHudBomb.render(engine->getForegroundSurface(), 479, 119, 578, 687, 300, 22, 42, 50);
    else
        drawMiniBomb(engine, 300, 18);

    int bombsLeft = m_pPlayer ? m_pPlayer->getBombCount() - (int)m_pPlayerBombs.size() : 0;
    if (bombsLeft < 0) bombsLeft = 0;
    snprintf(buf, sizeof(buf), "x %d", bombsLeft);
    engine->drawForegroundString(365, 34, buf, 0xb8b8b8, hudFont);

    // Timer
    int secs = (engine->getModifiedTime() - m_iStartTime) / 1000;
    std::string clock = GameplayLogic::formatClock(secs);
    drawHudPanel(engine, 535, 18, 765, 78);
    if (m_imgHudTimer.exists())
        m_imgHudTimer.render(engine->getForegroundSurface(), 354, 125, 691, 825, 560, 20, 42, 50);
    else
        drawStopwatch(engine, 560, 20);
    engine->drawForegroundString(625, 30, clock.c_str(), 0xb8b8b8, hudFont);

    // Enemies remaining
    int alive = 0;
    for (int i = 0; i < (int)m_pEnemies.size(); i++)
        if (m_pEnemies[i] && m_pEnemies[i]->isAlive()) alive++;
    int total = (int)m_pEnemies.size();
    if (m_imgHudEnemy.exists())
        m_imgHudEnemy.render(engine->getForegroundSurface(), 508, 208, 527, 552, 1115, 26, 48, 50);
    else
        drawSkull(engine, 1115, 25);
    snprintf(buf, sizeof(buf), "%d / %d", alive, total);
    engine->drawForegroundString(1170, 34, buf, 0xb8b8b8, hudFont);

    Font* hintFont = engine->getFont("resources/Cornerstone Regular.ttf", 20);
    engine->drawForegroundString(20, 76, "S SAVE   ESC PAUSE", 0xf2dfb8, hintFont);
    drawFogOverlay(engine);

    if (m_iSaveMessageUntil > engine->getModifiedTime())
    {
        Font* savedFont = engine->getFont("resources/Cornerstone Regular.ttf", 34);
        drawHudPanel(engine, 548, 85, 752, 135);
        engine->drawForegroundString(585, 94, "SAVED", 0xffd36a, savedFont);
    }
}

void PlayingState::drawUnderneath(Scykc5Engine* /*engine*/)
{
    // Nothing to draw underneath
}

void PlayingState::drawFogOverlay(Scykc5Engine* engine)
{
    if (!m_modeConfig.fogEnabled || !m_pPlayer)
        return;

    DrawingSurface* surface = engine->getForegroundSurface();
    GridPos playerTile = { m_pPlayer->getTileX(), m_pPlayer->getTileY() };
    const int tileSize = Scykc5TileManager::TILE_SIZE;
    const int left = m_oTiles.getScreenXForTileX(0);
    const int top = m_oTiles.getScreenYForTileY(0);
    float centreX = (float)(left + playerTile.x * tileSize + tileSize / 2);
    float centreY = (float)(top + playerTile.y * tileSize + tileSize / 2);
    float radius = (float)m_iFogRevealRadiusTiles * (float)tileSize + (float)tileSize * 0.55f;
    float radiusSquared = radius * radius;
    float softEdge = (float)tileSize * 1.15f;
    float fadeStart = radius - softEdge;
    if (fadeStart < 1.0f)
        fadeStart = 1.0f;

    for (int y = ROOM_TOP; y <= ROOM_BOTTOM; ++y)
    {
        for (int x = ROOM_LEFT; x <= ROOM_RIGHT; ++x)
        {
            float dx = (float)x - centreX;
            float dy = (float)y - centreY;
            float distSquared = dx * dx + dy * dy;
            if (distSquared <= fadeStart * fadeStart)
                continue;

            unsigned int c = surface->rawGetPixel(x, y);
            int darkPercent = 7;
            if (distSquared < radiusSquared)
            {
                float dist = std::sqrt(distSquared);
                float t = (dist - fadeStart) / (radius - fadeStart);
                if (t < 0.0f) t = 0.0f;
                if (t > 1.0f) t = 1.0f;
                darkPercent = 100 - (int)(t * 93.0f);
            }
            int r = ((c >> 16) & 0xff) * darkPercent / 100;
            int g = ((c >> 8) & 0xff) * darkPercent / 100;
            int bluePercent = std::min(100, darkPercent + 2);
            int b = (c & 0xff) * bluePercent / 100;
            surface->rawSetPixel(x, y, (unsigned int)((r << 16) | (g << 8) | b));
        }
    }
}

Enemy* PlayingState::createEnemyForMode(
    Scykc5Engine* engine,
    EnemyArchetype type,
    EnemySkin skin,
    int startTileX,
    int startTileY)
{
    const char* spritePath = spritePathForSkin(skin);
    Enemy* enemy = nullptr;
    if (type == EnemyArchetype::Chaser)
        enemy = new ChaserEnemy(engine, &m_oTiles, m_pPlayer, startTileX, startTileY, spritePath);
    else if (type == EnemyArchetype::Predictor)
        enemy = new PredictorEnemy(engine, &m_oTiles, m_pPlayer, startTileX, startTileY, spritePath);
    else
        enemy = new RandomEnemy(engine, &m_oTiles, m_pPlayer, startTileX, startTileY, spritePath);

    enemy->applyDifficultyTuning(
        m_modeConfig.enemySpeedPercent,
        m_modeConfig.enemyBombCooldownPercent);
    return enemy;
}

EnemyArchetype PlayingState::enemyTypeFromSnapshot(int type) const
{
    if (type == 1)
        return EnemyArchetype::Chaser;
    if (type == 2)
        return EnemyArchetype::Predictor;
    return EnemyArchetype::Random;
}

const char* PlayingState::spritePathForSkin(EnemySkin skin) const
{
    if (skin == EnemySkin::EnemyTwo)
        return "resources/game_enemy_2_sheet.png";
    if (skin == EnemySkin::EnemyThree)
        return "resources/game_enemy_3_sheet.png";
    return "resources/game_enemy_1_sheet.png";
}

int PlayingState::setupObjects(Scykc5Engine* engine)
{
    m_pEnemies.clear();
    m_pPowerUps.clear();
    m_pActiveBombs.clear();
    m_pPlayerBombs.clear();

    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(5);

    m_pPlayer = new Player(engine, &m_oTiles);
    m_pPlayer->setVisible(true);
    engine->storeObjectInArray(0, m_pPlayer);
    engine->notifyObjectsAboutKeys(true);
    if (!m_bHasLoadedSnapshot)
    {
        m_pPlayer->setBombCount(m_modeConfig.playerStartBombCount);
        m_pPlayer->setBombRange(m_modeConfig.playerStartBombRange);
    }

    m_pExplosion = new Explosion(engine, &m_oTiles);
    m_pExplosion->setVisible(false);
    engine->storeObjectInArray(1, m_pExplosion);

    EnemyArchetype type0 = m_bHasLoadedSnapshot ? enemyTypeFromSnapshot(m_loadedSnapshot.enemies[0].type) : m_modeConfig.enemyType0;
    EnemyArchetype type1 = m_bHasLoadedSnapshot ? enemyTypeFromSnapshot(m_loadedSnapshot.enemies[1].type) : m_modeConfig.enemyType1;
    EnemyArchetype type2 = m_bHasLoadedSnapshot ? enemyTypeFromSnapshot(m_loadedSnapshot.enemies[2].type) : m_modeConfig.enemyType2;

    Enemy* e0 = createEnemyForMode(engine, type0, m_modeConfig.enemySkin0, 16, 1);
    e0->setVisible(true);
    engine->storeObjectInArray(2, e0);
    m_pEnemies.push_back(e0);

    Enemy* e1 = createEnemyForMode(engine, type1, m_modeConfig.enemySkin1, 1, 7);
    e1->setVisible(true);
    engine->storeObjectInArray(3, e1);
    m_pEnemies.push_back(e1);

    Enemy* e2 = createEnemyForMode(engine, type2, m_modeConfig.enemySkin2, 15, 7);
    e2->setVisible(true);
    engine->storeObjectInArray(4, e2);
    m_pEnemies.push_back(e2);

    if (m_bHasLoadedSnapshot)
    {
        m_bSwitchActivated = m_loadedSnapshot.switchActivated;

        if (m_pPlayer)
        {
            m_pPlayer->setBombCount(m_loadedSnapshot.playerBombCount);
            m_pPlayer->setBombRange(m_loadedSnapshot.playerBombRange);
            m_pPlayer->setHealth(m_loadedSnapshot.playerHealth);
            m_pPlayer->restoreState(
                m_loadedSnapshot.playerScreenX,
                m_loadedSnapshot.playerScreenY,
                m_loadedSnapshot.playerMoving,
                m_loadedSnapshot.playerTileX,
                m_loadedSnapshot.playerTileY);
        }

        for (int i = 0; i < m_loadedSnapshot.enemyCount && i < (int)m_pEnemies.size() && i < 3; ++i)
        {
            Enemy* e = m_pEnemies[i];
            e->restoreState(
                m_loadedSnapshot.enemies[i].tileX,
                m_loadedSnapshot.enemies[i].tileY,
                m_loadedSnapshot.enemies[i].targetTileX,
                m_loadedSnapshot.enemies[i].targetTileY,
                m_loadedSnapshot.enemies[i].screenX,
                m_loadedSnapshot.enemies[i].screenY,
                m_loadedSnapshot.enemies[i].moving);
            if (!m_loadedSnapshot.enemies[i].alive)
                e->die();
            else
                e->setHealth(m_loadedSnapshot.enemies[i].health);
        }

        for (int i = 0; i < m_loadedSnapshot.bombCount && i < 16; ++i)
        {
            const GameSnapshot::BombData& data = m_loadedSnapshot.bombs[i];
            if (data.remainingFuseMs <= 0)
                continue;
            BombOwner owner = data.owner == (int)BombOwner::Enemy ? BombOwner::Enemy : BombOwner::Player;
            Bomb* b = new Bomb(engine, &m_oTiles, data.tileX, data.tileY, data.range, owner, data.remainingFuseMs);
            m_pActiveBombs.push_back(b);
            if (owner == BombOwner::Player)
                m_pPlayerBombs.push_back(b);
            engine->appendObjectToArray(b);
            m_oTiles.setMapValue(data.tileX, data.tileY, Scykc5TileManager::bomb_tile);
        }

        for (int i = 0; i < m_loadedSnapshot.powerUpCount && i < 32; ++i)
        {
            const GameSnapshot::PowerUpData& data = m_loadedSnapshot.powerUps[i];
            PowerUp::Type type = PowerUp::ExtraBomb;
            if (data.type == (int)PowerUp::SpeedBoost)
                type = PowerUp::SpeedBoost;
            else if (data.type == (int)PowerUp::BombPower)
                type = PowerUp::BombPower;
            spawnPowerUp(engine, data.tileX, data.tileY, type);
        }

        refreshActorDrawOrder(engine);
    }

    return 0;
}

void PlayingState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_ESCAPE)
    {
        engine->transitionToPaused();
        return;
    }

    if (iKeyCode == SDLK_s)
    {
        // Save game state: tile map + player + enemies
        GameSnapshot snap;
        memset(&snap, 0, sizeof(snap));
        snap.version = SaveManager::SNAPSHOT_VERSION;

        if (m_pPlayer)
        {
            snap.playerTileX       = m_pPlayer->getTileX();
            snap.playerTileY       = m_pPlayer->getTileY();
            snap.playerScreenX     = m_pPlayer->getDrawingRegionLeft();
            snap.playerScreenY     = m_pPlayer->getDrawingRegionTop();
            snap.playerMoving      = m_pPlayer->isMoving();
            snap.playerBombCount   = m_pPlayer->getBombCount();
            snap.playerBombRange   = m_pPlayer->getBombRange();
            snap.playerHealth      = m_pPlayer->getHealth();
        }

        for (int y = 0; y < ROWS; y++)
            for (int x = 0; x < COLS; x++)
                snap.tiles[y * COLS + x] = m_oTiles.getMapValue(x, y);

        snap.enemyCount = (int)m_pEnemies.size();
        for (int i = 0; i < snap.enemyCount && i < 3; i++)
        {
            Enemy* e = m_pEnemies[i];
            // Determine type by dynamic_cast order
            if (dynamic_cast<RandomEnemy*>(e))    snap.enemies[i].type = 0;
            else if (dynamic_cast<ChaserEnemy*>(e))   snap.enemies[i].type = 1;
            else                                       snap.enemies[i].type = 2;
            snap.enemies[i].tileX = e->getTileX();
            snap.enemies[i].tileY = e->getTileY();
            snap.enemies[i].targetTileX = e->getTargetTileX();
            snap.enemies[i].targetTileY = e->getTargetTileY();
            snap.enemies[i].screenX = e->getDrawingRegionLeft();
            snap.enemies[i].screenY = e->getDrawingRegionTop();
            snap.enemies[i].moving = e->isInterpolating();
            snap.enemies[i].alive = e->isAlive();
            snap.enemies[i].health = e->getHealth();
        }
        snap.bombCount = 0;
        for (int i = 0; i < (int)m_pActiveBombs.size() && snap.bombCount < 16; ++i)
        {
            Bomb* b = m_pActiveBombs[i];
            if (!b || b->isFinished())
                continue;
            int out = snap.bombCount++;
            snap.bombs[out].tileX = b->getTileX();
            snap.bombs[out].tileY = b->getTileY();
            snap.bombs[out].range = b->getRange();
            snap.bombs[out].owner = (int)b->getOwner();
            snap.bombs[out].remainingFuseMs = b->getRemainingFuseMs(engine->getModifiedTime());
        }
        snap.powerUpCount = 0;
        for (int i = 0; i < (int)m_pPowerUps.size() && snap.powerUpCount < 32; ++i)
        {
            PowerUp* pu = m_pPowerUps[i];
            if (!pu)
                continue;
            int out = snap.powerUpCount++;
            snap.powerUps[out].tileX = pu->getTileX();
            snap.powerUps[out].tileY = pu->getTileY();
            snap.powerUps[out].type = (int)pu->getType();
        }
        snap.score = engine->getScore();
        snap.startTimeOffset = engine->getModifiedTime() - m_iStartTime;
        snap.switchActivated = m_bSwitchActivated;
        snap.gameMode = (int)m_modeConfig.mode;
        snap.fogRevealRadiusTiles = m_iFogRevealRadiusTiles;

        if (SaveManager::saveGameState(SaveManager::SAVE_PATH, snap))
            m_iSaveMessageUntil = engine->getModifiedTime() + 1400;
        SaveManager::saveLevel("resources/saves/level.txt", snap.tiles);
        engine->redrawDisplay();
        return;
    }
}

void PlayingState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)engine;
    (void)x;
    (void)y;
    if (btn == SDL_BUTTON_LEFT && m_pPlayer)
        tryPlaceBomb(engine, m_pPlayer->getTileX(), m_pPlayer->getTileY());
}

void PlayingState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)iCurrentTime;
    checkPowerUpCollection(engine);
    if (m_modeConfig.enemyPowerUpsEnabled)
        checkEnemyPowerUpCollection(engine);
    cleanupFinishedBombs(engine);
    if (m_modeConfig.fogEnabled)
        engine->redrawDisplay();

    // Process deferred state transitions AFTER the update loop completes,
    // so we never destroy PlayingState while iterating over its objects
    if (m_bPendingLose)
    {
        m_bPendingLose = false;
        engine->transitionToLose(buildLoseSummary(engine));
        return;
    }
    if (m_bPendingWin)
    {
        m_bPendingWin = false;
        engine->transitionToWin(buildWinSummary(engine));
        return;
    }
}

LoseSummary PlayingState::buildLoseSummary(Scykc5Engine* engine) const
{
    LoseSummary summary;
    summary.cause = m_pendingLoseCause;
    summary.elapsedSeconds = (engine->getModifiedTime() - m_iStartTime) / 1000;
    summary.totalEnemies = (int)m_pEnemies.size();
    summary.enemiesDefeated = 0;
    for (int i = 0; i < (int)m_pEnemies.size(); ++i)
        if (m_pEnemies[i] && !m_pEnemies[i]->isAlive())
            ++summary.enemiesDefeated;
    summary.cratesDestroyed = m_iCratesDestroyed;
    return summary;
}

WinSummary PlayingState::buildWinSummary(Scykc5Engine* engine) const
{
    WinSummary summary;
    summary.elapsedSeconds = (engine->getModifiedTime() - m_iStartTime) / 1000;
    summary.totalEnemies = (int)m_pEnemies.size();
    summary.enemiesDefeated = 0;
    for (int i = 0; i < (int)m_pEnemies.size(); ++i)
        if (m_pEnemies[i] && !m_pEnemies[i]->isAlive())
            ++summary.enemiesDefeated;
    summary.playerHealth = m_pPlayer ? m_pPlayer->getHealth() : 0;
    summary.maxHealth = m_pPlayer ? m_pPlayer->getMaxHealth() : 3;
    summary.cratesDestroyed = m_iCratesDestroyed;
    summary.score = GameplayLogic::victoryScore(
        summary.elapsedSeconds,
        summary.playerHealth,
        summary.maxHealth,
        summary.cratesDestroyed,
        summary.enemiesDefeated);
    engine->setScore(summary.score);
    return summary;
}

void PlayingState::tryPlaceBomb(Scykc5Engine* engine, int tileX, int tileY)
{
    if (!m_pPlayer) return;
    if ((int)m_pPlayerBombs.size() >= m_pPlayer->getBombCount()) return;
    if (tileX < 0 || tileX >= COLS || tileY < 0 || tileY >= ROWS) return;
    int val = m_oTiles.getMapValue(tileX, tileY);
    if (val == Scykc5TileManager::wall || val == Scykc5TileManager::stone ||
        val == Scykc5TileManager::fence || val == Scykc5TileManager::switch_tile ||
        val == Scykc5TileManager::door_tile || val == Scykc5TileManager::bomb_tile)
        return;

    Bomb* b = new Bomb(engine, &m_oTiles, tileX, tileY, m_pPlayer ? m_pPlayer->getBombRange() : 1, BombOwner::Player, m_modeConfig.bombFuseMs);
    m_pActiveBombs.push_back(b);
    m_pPlayerBombs.push_back(b);
    engine->appendObjectToArray(b);
    refreshActorDrawOrder(engine);

    // Mark tile as bomb (blocks movement)
    m_oTiles.setMapValue(tileX, tileY, Scykc5TileManager::bomb_tile);

    // Player can walk off this bomb until they fully clear it (Bomberman mechanic)
    m_pPlayer->addExemptBomb(tileX, tileY);
}

void PlayingState::explodeAt(Scykc5Engine* engine, int tileX, int tileY, int range, BombOwner owner)
{
    // Clear bomb tile back to empty
    if (m_oTiles.getMapValue(tileX, tileY) == Scykc5TileManager::bomb_tile)
        m_oTiles.setMapValue(tileX, tileY, 0);

    std::vector<BlastTile> blastTiles;
    BlastTile center;
    center.x = tileX; center.y = tileY; center.type = BlastTile::CENTER;
    blastTiles.push_back(center);

    // Direction: right, left, down, up
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    const BlastTile::Type armTypes[4]  = { BlastTile::ARM_RIGHT, BlastTile::ARM_LEFT, BlastTile::ARM_DOWN, BlastTile::ARM_UP };
    const BlastTile::Type endTypes[4]  = { BlastTile::END_RIGHT, BlastTile::END_LEFT, BlastTile::END_DOWN, BlastTile::END_UP };

    for (int i = 0; i < 4; i++)
    {
        for (int step = 1; step <= range; step++)
        {
            int nextTileX = tileX + dx[i] * step;
            int nextTileY = tileY + dy[i] * step;

            if (nextTileX < 0 || nextTileX >= COLS || nextTileY < 0 || nextTileY >= ROWS) break;

            int value = m_oTiles.getMapValue(nextTileX, nextTileY);

            if (value == Scykc5TileManager::wall
                || value == Scykc5TileManager::stone
                || value == Scykc5TileManager::door_tile)
                break;  // indestructible tiles stop blast

            BlastTile bt;
            bt.x = nextTileX;
            bt.y = nextTileY;
            // Last step in range or next tile would be blocked -> end cap
            bool isLast = (step == range);
            if (!isLast)
            {
                int peekX = tileX + dx[i] * (step + 1);
                int peekY = tileY + dy[i] * (step + 1);
                if (peekX < 0 || peekX >= COLS || peekY < 0 || peekY >= ROWS)
                    isLast = true;
                else if (m_oTiles.getMapValue(peekX, peekY) == Scykc5TileManager::wall
                    || m_oTiles.getMapValue(peekX, peekY) == Scykc5TileManager::stone
                    || m_oTiles.getMapValue(peekX, peekY) == Scykc5TileManager::door_tile
                    || m_oTiles.getMapValue(peekX, peekY) == Scykc5TileManager::switch_tile
                    || m_oTiles.getMapValue(peekX, peekY) == Scykc5TileManager::fence)
                    isLast = true;
            }
            bt.type = isLast ? endTypes[i] : armTypes[i];

            if (value == Scykc5TileManager::switch_tile)
            {
                bt.type = endTypes[i];
                blastTiles.push_back(bt);

                if (!m_bSwitchActivated)
                {
                    m_bSwitchActivated = true;
                    m_oTiles.setMapValue(nextTileX, nextTileY, Scykc5TileManager::empty);

                    for (int row = 0; row < ROWS; ++row)
                        for (int col = 0; col < COLS; ++col)
                            if (m_oTiles.getMapValue(col, row) == Scykc5TileManager::door_tile)
                                m_oTiles.setMapValue(col, row, Scykc5TileManager::empty);

                    engine->lockBackgroundForDrawing();
                    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
                    engine->unlockBackgroundForDrawing();
                    engine->redrawDisplay();
                }

                break;  // switch stops further blast in this direction
            }

            // If this is a fence, it's always an end cap
            if (value == Scykc5TileManager::fence)
            {
                bt.type = endTypes[i];
                blastTiles.push_back(bt);
                m_oTiles.setMapValue(nextTileX, nextTileY, 0);
                if (owner == BombOwner::Player)
                    ++m_iCratesDestroyed;
                {
                    int roll = rand() % 100;
                    int extraCutoff = m_modeConfig.extraBombShare;
                    int speedCutoff = extraCutoff + m_modeConfig.speedShare;
                    int powerCutoff = speedCutoff + m_modeConfig.powerShare;
                    int dropCutoff = m_modeConfig.powerUpDropPercent;
                    if (powerCutoff > dropCutoff)
                        powerCutoff = dropCutoff;
                    if (speedCutoff > powerCutoff)
                        speedCutoff = powerCutoff;
                    if (extraCutoff > speedCutoff)
                        extraCutoff = speedCutoff;

                    if (roll < extraCutoff)
                        spawnPowerUp(engine, nextTileX, nextTileY, PowerUp::ExtraBomb);
                    else if (roll < speedCutoff)
                        spawnPowerUp(engine, nextTileX, nextTileY, PowerUp::SpeedBoost);
                    else if (roll < powerCutoff)
                        spawnPowerUp(engine, nextTileX, nextTileY, PowerUp::BombPower);
                }
                break;  // fence stops further blast in this direction
            }

            blastTiles.push_back(bt);
        }
    }

    // Chain reaction: trigger any bombs caught in the blast
    std::vector<Bomb*> chainBombs;
    for (int i = 0; i < (int)m_pActiveBombs.size(); i++)
    {
        Bomb* ob = m_pActiveBombs[i];
        if (ob->isFinished()) continue;
        if (ob->getTileX() == tileX && ob->getTileY() == tileY) continue;  // this bomb (already exploding)
        for (int j = 0; j < (int)blastTiles.size(); j++)
        {
            if (ob->getTileX() == blastTiles[j].x && ob->getTileY() == blastTiles[j].y)
            {
                chainBombs.push_back(ob);
                break;
            }
        }
    }

    std::vector<GridPos> blast;
    for (int i = 0; i < (int)blastTiles.size(); ++i)
        blast.push_back(GridPos{blastTiles[i].x, blastTiles[i].y});

    // Damage any enemies in blast tiles
    std::vector<Enemy*> toRemove;
    for (int i = 0; i < (int)m_pEnemies.size(); i++)
    {
        Enemy* e = m_pEnemies[i];
        if (!e || !e->isAlive()) continue;
        if (GameplayLogic::blastHitsRect(
                blast,
                GameplayLogic::actorFootCollisionRect(e->getBoundsRect()),
                ROOM_LEFT,
                ROOM_TOP,
                Scykc5TileManager::TILE_SIZE,
                COLS,
                ROWS))
        {
            e->takeDamage(engine->getModifiedTime());
            if (e->getHealth() <= 0)
                toRemove.push_back(e);
        }
    }
    for (int i = 0; i < (int)toRemove.size(); i++)
        killEnemy(engine, toRemove[i]);

    // Damage player only when opaque player pixels overlap opaque explosion pixels.
    if (m_pPlayer && m_pExplosion && m_pExplosion->playerPixelOverlapsBlast(*m_pPlayer, blastTiles))
    {
        m_pPlayer->takeDamage(engine->getModifiedTime());
        if (!m_pPlayer->isAlive())
        {
            m_pendingLoseCause = GameplayLogic::loseCauseForBombOwner(owner);
            m_bPendingLose = true;
        }
    }

    engine->lockBackgroundForDrawing();
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
    engine->unlockBackgroundForDrawing();

    if (!m_pExplosion) return;
    m_pExplosion->trigger(blastTiles, engine->getModifiedTime());
    engine->redrawDisplay();

    // Trigger chain reactions (deferred to avoid invalidating iterators)
    for (int i = 0; i < (int)chainBombs.size(); i++)
    {
        Bomb* cb = chainBombs[i];
        if (!cb->isFinished())
        {
            int cx = cb->getTileX();
            int cy = cb->getTileY();
            int cr = cb->getRange();
            BombOwner co = cb->getOwner();
            cb->forceFinish();
            explodeAt(engine, cx, cy, cr, co);
        }
    }
}

bool PlayingState::tileBlocksPlayer(int tileX, int tileY) const
{
    int value = m_oTiles.getMapValue(tileX, tileY);
    return !(value == Scykc5TileManager::empty
        || value == Scykc5TileManager::visited
        || value == Scykc5TileManager::powerup_bomb
        || value == Scykc5TileManager::powerup_speed
        || value == Scykc5TileManager::powerup_power);
}

void PlayingState::checkPlayerEnemyCollision(Scykc5Engine* engine)
{
    if (!m_pPlayer) return;
    // Circle collision: use pixel centres rather than tile equality
    // Threshold: 75% of tile size so enemies feel fair (overlap needed, not just same tile)
    const float threshold = Scykc5TileManager::TILE_SIZE * 0.75f;
    for (int i = 0; i < (int)m_pEnemies.size(); i++)
    {
        Enemy* e = m_pEnemies[i];
        if (!e || !e->isAlive()) continue;
        int dx = e->getPixelCentreX() - m_pPlayer->getPixelCentreX();
        int dy = e->getPixelCentreY() - m_pPlayer->getPixelCentreY();
        float dist = std::sqrt((float)(dx*dx + dy*dy));
        if (dist < threshold)
        {
            m_pPlayer->takeDamage(engine->getModifiedTime());
            if (!m_pPlayer->isAlive())
            {
                m_pendingLoseCause = LoseCause::Enemy;
                m_bPendingLose = true;
            }
            return;
        }
    }
}

void PlayingState::killEnemy(Scykc5Engine* engine, Enemy* e)
{
    engine->addScore(500);  // 500 points per enemy killed
    e->die();
    m_iFogRevealRadiusTiles = fogRadiusAfterEnemyKill(m_modeConfig, m_iFogRevealRadiusTiles);
    engine->drawableObjectsChanged();

    // Win condition: all enemies dead — defer so we don't destroy state mid-loop.
    // Keep defeated enemies in m_pEnemies so HUD and save/load can preserve 0/3.
    bool anyAlive = false;
    for (int i = 0; i < (int)m_pEnemies.size(); ++i)
        if (m_pEnemies[i] && m_pEnemies[i]->isAlive())
            anyAlive = true;
    if (!anyAlive)
        m_bPendingWin = true;
}

void PlayingState::spawnPowerUp(Scykc5Engine* engine, int tx, int ty, PowerUp::Type type)
{
    PowerUp* pu = new PowerUp(engine, &m_oTiles, tx, ty, type);
    m_pPowerUps.push_back(pu);
    engine->appendObjectToArray(pu);   // dynamic ADD mid-game
    refreshActorDrawOrder(engine);
}

void PlayingState::collectPowerUp(Scykc5Engine* engine, PowerUp* pu)
{
    engine->addScore(100);

    // Apply power-up effect to player
    if (m_pPlayer)
    {
        if (pu->getType() == PowerUp::ExtraBomb)
            m_pPlayer->addBomb();
        else if (pu->getType() == PowerUp::SpeedBoost)
            m_pPlayer->addSpeed();
        else if (pu->getType() == PowerUp::BombPower)
            m_pPlayer->addPower();
    }

    engine->lockBackgroundForDrawing();
    m_oTiles.collectPowerUp(pu->getTileX(), pu->getTileY(), engine, engine->getBackgroundSurface());
    engine->unlockBackgroundForDrawing();

    engine->removeDisplayableObject(pu);
    engine->drawableObjectsChanged();
    m_pPowerUps.erase(std::remove(m_pPowerUps.begin(), m_pPowerUps.end(), pu), m_pPowerUps.end());
    delete pu;
}

void PlayingState::checkPowerUpCollection(Scykc5Engine* engine)
{
    if (!m_pPlayer) return;

    PixelRect playerPickupRect = GameplayLogic::insetRect(m_pPlayer->getBoundsRect(), 14.0f);

    std::vector<PowerUp*> toCollect;
    for (int i = 0; i < (int)m_pPowerUps.size(); i++)
    {
        PowerUp* pu = m_pPowerUps[i];
        if (!pu) continue;

        if (GameplayLogic::rectsOverlap(playerPickupRect, pu->getPickupRect()))
            toCollect.push_back(pu);
    }
    for (int i = 0; i < (int)toCollect.size(); i++)
        collectPowerUp(engine, toCollect[i]);
}

void PlayingState::enemyPlaceBomb(Scykc5Engine* engine, int tileX, int tileY, int range)
{
    int val = m_oTiles.getMapValue(tileX, tileY);
    if (val == Scykc5TileManager::wall || val == Scykc5TileManager::stone ||
        val == Scykc5TileManager::fence || val == Scykc5TileManager::switch_tile ||
        val == Scykc5TileManager::door_tile || val == Scykc5TileManager::bomb_tile)
        return;

    Bomb* b = new Bomb(engine, &m_oTiles, tileX, tileY, range, BombOwner::Enemy, m_modeConfig.bombFuseMs);
    m_pActiveBombs.push_back(b);
    engine->appendObjectToArray(b);
    refreshActorDrawOrder(engine);
    m_oTiles.setMapValue(tileX, tileY, Scykc5TileManager::bomb_tile);

    // If the player's collision rect overlaps this bomb tile, grant exemption
    // so they can walk away (same Bomberman mechanic as player-placed bombs).
    if (m_pPlayer)
    {
        float ts = (float)Scykc5TileManager::TILE_SIZE;
        float rl = (float)m_oTiles.getScreenXForTileX(0);
        float rt = (float)m_oTiles.getScreenYForTileY(0);
        float bx = rl + (float)tileX * ts;
        float by = rt + (float)tileY * ts;
        PixelRect playerRect = GameplayLogic::actorFootCollisionRect(m_pPlayer->getBoundsRect());
        PixelRect bombRect = { bx, by, ts, ts };
        if (GameplayLogic::rectsOverlap(playerRect, bombRect))
            m_pPlayer->addExemptBomb(tileX, tileY);
    }
}

void PlayingState::refreshActorDrawOrder(Scykc5Engine* engine)
{
    // Dynamic objects are appended on top by the framework. Keep bombs and
    // power-ups on the floor layer so actors visibly stand over them.
    if (m_pPlayer)
        engine->moveToLast(m_pPlayer);

    for (int i = 0; i < (int)m_pEnemies.size(); i++)
    {
        if (m_pEnemies[i] && m_pEnemies[i]->isAlive())
            engine->moveToLast(m_pEnemies[i]);
    }

    if (m_pExplosion)
        engine->moveToLast(m_pExplosion);
}

void PlayingState::checkEnemyPowerUpCollection(Scykc5Engine* engine)
{
    const int ts = Scykc5TileManager::TILE_SIZE;

    for (int ei = 0; ei < (int)m_pEnemies.size(); ei++)
    {
        Enemy* e = m_pEnemies[ei];
        if (!e || !e->isAlive()) continue;

        std::vector<PowerUp*> toCollect;
        for (int i = 0; i < (int)m_pPowerUps.size(); i++)
        {
            PowerUp* pu = m_pPowerUps[i];
            if (!pu) continue;
            if (e->getTileX() == pu->getTileX() && e->getTileY() == pu->getTileY())
            {
                // Apply to enemy
                if (pu->getType() == PowerUp::ExtraBomb)
                    e->addBomb();
                else if (pu->getType() == PowerUp::SpeedBoost)
                    e->addSpeed();
                else if (pu->getType() == PowerUp::BombPower)
                    e->addPower();

                toCollect.push_back(pu);
            }
        }
        for (int i = 0; i < (int)toCollect.size(); i++)
        {
            PowerUp* pu = toCollect[i];
            engine->lockBackgroundForDrawing();
            m_oTiles.collectPowerUp(pu->getTileX(), pu->getTileY(), engine, engine->getBackgroundSurface());
            engine->unlockBackgroundForDrawing();
            engine->removeDisplayableObject(pu);
            engine->drawableObjectsChanged();
            m_pPowerUps.erase(std::remove(m_pPowerUps.begin(), m_pPowerUps.end(), pu), m_pPowerUps.end());
            delete pu;
        }
    }
}

std::vector<BombInfo> PlayingState::getActiveBombInfo(int iCurrentTime) const
{
    std::vector<BombInfo> result;
    for (int i = 0; i < (int)m_pActiveBombs.size(); i++)
    {
        Bomb* b = m_pActiveBombs[i];
        if (!b->isFinished())
        {
            BombInfo info;
            info.x = b->getTileX();
            info.y = b->getTileY();
            info.range = b->getRange();
            info.remainingMs = b->getRemainingFuseMs(iCurrentTime);
            info.fuseMs = b->getFuseMs();
            result.push_back(info);
        }
    }
    return result;
}

void PlayingState::cleanupFinishedBombs(Scykc5Engine* engine)
{
    std::vector<Bomb*> toRemove;
    for (int i = 0; i < (int)m_pActiveBombs.size(); i++)
        if (m_pActiveBombs[i]->isFinished())
            toRemove.push_back(m_pActiveBombs[i]);

    for (int i = 0; i < (int)toRemove.size(); i++)
    {
        Bomb* b = toRemove[i];
        // Clear bomb tile if still marked
        if (m_oTiles.getMapValue(b->getTileX(), b->getTileY()) == Scykc5TileManager::bomb_tile)
            m_oTiles.setMapValue(b->getTileX(), b->getTileY(), 0);
        engine->removeDisplayableObject(b);
        engine->drawableObjectsChanged();
        m_pActiveBombs.erase(std::remove(m_pActiveBombs.begin(), m_pActiveBombs.end(), b), m_pActiveBombs.end());
        m_pPlayerBombs.erase(std::remove(m_pPlayerBombs.begin(), m_pPlayerBombs.end(), b), m_pPlayerBombs.end());
        delete b;
    }
}
