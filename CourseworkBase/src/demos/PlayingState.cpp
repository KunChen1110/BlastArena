#include "header.h"
#include "PlayingState.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include "Explosion.h"
#include "Scykc5TileManagerV2.h"
#include "PowerUp.h"
#include "RandomEnemy.h"
#include "ChaserEnemy.h"
#include "PredictorEnemy.h"
#include "SaveManager.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>

const char* PlayingState::LEVEL[20] =
{
    "####################################",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..................................#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#..................................#",
    "####################################"
};

PlayingState::PlayingState(bool loadFromSave)
    : m_bLoadFromSave(loadFromSave)
{
}

PlayingState::~PlayingState()
{
}

void PlayingState::onEnter(Scykc5Engine* engine)
{
    m_iStartTime = engine->getModifiedTime();
    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);

    if (m_bLoadFromSave)
    {
        // Try to load tile map from saved level file
        int savedTiles[COLS * ROWS];
        if (SaveManager::loadLevel("resources/saves/level.txt", savedTiles))
        {
            for (int y = 0; y < ROWS; y++)
                for (int x = 0; x < COLS; x++)
                    m_oTiles.setMapValue(x, y, savedTiles[y * COLS + x]);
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
            if (c == '#') value = 1;
            else if (c == '*') value = 2;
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
            if (c == '#') value = 1;
            else if (c == '*') value = 2;
            else value = 0;
            m_oTiles.setMapValue(x, y, value);
        }
    }
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
}

void PlayingState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x800000);

    // Draw HUD bar
    engine->drawBackgroundRectangle(0, 0, engine->getWindowWidth() - 1, UI_H + ROOM_MARGIN, 0x000000);

    // Life indicators (decorative)
    engine->drawBackgroundTriangle(30, 15, 55, 65, 80, 15, 0x8B0000);
    engine->drawBackgroundTriangle(100, 15, 125, 65, 150, 15, 0x8B0000);
    engine->drawBackgroundTriangle(170, 15, 195, 65, 220, 15, 0x8B0000);

    // Draw room
    engine->drawBackgroundRectangle(ROOM_LEFT, ROOM_TOP, ROOM_RIGHT, ROOM_BOTTOM, 0x000000);

    // Room wall borders
    engine->drawBackgroundLine(ROOM_LEFT, ROOM_TOP, ROOM_RIGHT, ROOM_TOP, 0xFFFFFF);
    engine->drawBackgroundLine(ROOM_LEFT, ROOM_BOTTOM, ROOM_RIGHT, ROOM_BOTTOM, 0xFFFFFF);
    engine->drawBackgroundLine(ROOM_LEFT, ROOM_TOP, ROOM_LEFT, ROOM_BOTTOM, 0xFFFFFF);
    engine->drawBackgroundLine(ROOM_RIGHT, ROOM_TOP, ROOM_RIGHT, ROOM_BOTTOM, 0xFFFFFF);

    SimpleImage image = ImageManager::loadImage("resources/Board2.png", true);
    image.renderImage(
        engine->getBackgroundSurface(),
        0, 0,
        500, 10,
        image.getWidth() * 20,
        image.getHeight() * 10
    );

    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
}

void PlayingState::drawHUD(Scykc5Engine* engine)
{
    char buf[128];

    // Timer
    int secs = (engine->getModifiedTime() - m_iStartTime) / 1000;
    snprintf(buf, sizeof(buf), "Time: %ds", secs);
    engine->drawForegroundString(240, 25, buf, 0xFFFFFF, NULL);

    // Score
    snprintf(buf, sizeof(buf), "Score: %d", engine->getScore());
    engine->drawForegroundString(400, 25, buf, 0xFFDD00, NULL);

    // Bombs available
    int bombsLeft = m_pPlayer ? m_pPlayer->getBombCount() - (int)m_pActiveBombs.size() : 0;
    int bombsMax  = m_pPlayer ? m_pPlayer->getBombCount() : 1;
    snprintf(buf, sizeof(buf), "Bombs: %d/%d", bombsLeft, bombsMax);
    engine->drawForegroundString(570, 25, buf, 0xFF8800, NULL);

    // Enemies remaining
    int alive = 0;
    for (int i = 0; i < (int)m_pEnemies.size(); i++)
        if (m_pEnemies[i] && m_pEnemies[i]->isAlive()) alive++;
    snprintf(buf, sizeof(buf), "Enemies: %d", alive);
    engine->drawForegroundString(740, 25, buf, 0xFF4444, NULL);

    // Controls hint
    engine->drawForegroundString(30, 25, "ESC=Pause  S=Save", 0x888888, NULL);
}

void PlayingState::drawUnderneath(Scykc5Engine* engine)
{
    engine->drawBackgroundString(
        30, 445,
        "SPACE=Bomb  Arrows=Move  Mouse=Teleport  S=Save  ESC=Pause",
        0x555555, NULL
    );
}

int PlayingState::setupObjects(Scykc5Engine* engine)
{
    m_pEnemies.clear();
    m_pPowerUps.clear();
    m_pActiveBombs.clear();

    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(5);

    m_pPlayer = new Player(engine, &m_oTiles);
    m_pPlayer->setVisible(true);
    engine->storeObjectInArray(0, m_pPlayer);

    m_pExplosion = new Explosion(engine, &m_oTiles);
    m_pExplosion->setVisible(false);
    engine->storeObjectInArray(1, m_pExplosion);

    RandomEnemy* re = new RandomEnemy(engine, &m_oTiles, m_pPlayer, 34, 18);
    re->setVisible(true);
    engine->storeObjectInArray(2, re);
    m_pEnemies.push_back(re);

    ChaserEnemy* ce = new ChaserEnemy(engine, &m_oTiles, m_pPlayer, 34, 1);
    ce->setVisible(true);
    engine->storeObjectInArray(3, ce);
    m_pEnemies.push_back(ce);

    PredictorEnemy* pe = new PredictorEnemy(engine, &m_oTiles, m_pPlayer, 1, 18);
    pe->setVisible(true);
    engine->storeObjectInArray(4, pe);
    m_pEnemies.push_back(pe);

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

        if (m_pPlayer)
        {
            snap.playerTileX       = m_pPlayer->getTileX();
            snap.playerTileY       = m_pPlayer->getTileY();
            snap.playerBombCount   = m_pPlayer->getBombCount();
            snap.playerMoveInterval = 120;  // default (Player doesn't expose it yet)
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
            snap.enemies[i].alive = e->isAlive();
        }
        snap.score = engine->getScore();

        SaveManager::saveGameState(SaveManager::SAVE_PATH, snap);
        SaveManager::saveLevel("resources/saves/level.txt", snap.tiles);
        return;
    }
}

void PlayingState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)btn;
    if (m_pPlayer)
        m_pPlayer->setMousePosition(x, y);
}

void PlayingState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)iCurrentTime;
    checkPowerUpCollection(engine);
    cleanupFinishedBombs(engine);
}

void PlayingState::tryPlaceBomb(Scykc5Engine* engine, int tileX, int tileY)
{
    if (!m_pPlayer) return;
    if ((int)m_pActiveBombs.size() >= m_pPlayer->getBombCount()) return;

    Bomb* b = new Bomb(engine, &m_oTiles, tileX, tileY);
    m_pActiveBombs.push_back(b);
    engine->appendObjectToArray(b);
    engine->drawableObjectsChanged();
}

void PlayingState::explodeAt(Scykc5Engine* engine, int tileX, int tileY, int range)
{
    std::vector<std::pair<int,int>> blastTiles;
    blastTiles.push_back(std::make_pair(tileX, tileY));

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    for (int i = 0; i < 4; i++)
    {
        for (int step = 1; step <= range; step++)
        {
            int nextTileX = tileX + dx[i] * step;
            int nextTileY = tileY + dy[i] * step;

            if (nextTileX < 0 || nextTileX >= COLS || nextTileY < 0 || nextTileY >= ROWS) break;

            int value = m_oTiles.getMapValue(nextTileX, nextTileY);

            if (value == 1) break;  // permanent wall blocks and stops blast

            blastTiles.push_back(std::make_pair(nextTileX, nextTileY));

            if (value == 2)
            {
                m_oTiles.setMapValue(nextTileX, nextTileY, 0);
                if (rand() % 100 < 35)
                {
                    PowerUp::Type puType = (rand() % 2 == 0) ? PowerUp::ExtraBomb : PowerUp::SpeedBoost;
                    spawnPowerUp(engine, nextTileX, nextTileY, puType);
                }
                break;  // fence stops further blast in this direction
            }
        }
    }

    // Kill any enemies in blast tiles
    std::vector<Enemy*> toKill;
    for (int i = 0; i < (int)m_pEnemies.size(); i++)
    {
        Enemy* e = m_pEnemies[i];
        if (!e || !e->isAlive()) continue;
        for (int j = 0; j < (int)blastTiles.size(); j++)
        {
            if (e->getTileX() == blastTiles[j].first &&
                e->getTileY() == blastTiles[j].second)
            {
                toKill.push_back(e);
                break;
            }
        }
    }
    for (int i = 0; i < (int)toKill.size(); i++)
        killEnemy(engine, toKill[i]);

    engine->lockBackgroundForDrawing();
    m_oTiles.drawAllTiles(engine, engine->getBackgroundSurface());
    engine->unlockBackgroundForDrawing();

    if (!m_pExplosion) return;
    m_pExplosion->trigger(blastTiles, engine->getModifiedTime());
    engine->redrawDisplay();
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
            engine->transitionToLose();
            return;
        }
    }
}

void PlayingState::killEnemy(Scykc5Engine* engine, Enemy* e)
{
    engine->addScore(500);  // 500 points per enemy killed
    e->die();
    engine->removeDisplayableObject(e);
    engine->drawableObjectsChanged();
    m_pEnemies.erase(std::remove(m_pEnemies.begin(), m_pEnemies.end(), e), m_pEnemies.end());
    delete e;

    // Win condition: all enemies dead
    if (m_pEnemies.empty())
        engine->transitionToWin(engine->getScore());
}

void PlayingState::spawnPowerUp(Scykc5Engine* engine, int tx, int ty, PowerUp::Type type)
{
    PowerUp* pu = new PowerUp(engine, &m_oTiles, tx, ty, type);
    m_pPowerUps.push_back(pu);
    engine->appendObjectToArray(pu);   // dynamic ADD mid-game
    engine->drawableObjectsChanged();  // mandatory notification
}

void PlayingState::collectPowerUp(Scykc5Engine* engine, PowerUp* pu)
{
    engine->addScore(100);

    // Apply power-up effect to player
    if (m_pPlayer)
    {
        if (pu->getType() == PowerUp::ExtraBomb)
            m_pPlayer->addBomb();
        else
            m_pPlayer->addSpeed();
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

    // Pixel-accurate bounding-box overlap: player rect vs power-up rect
    // This is more precise than tile equality — collects as soon as sprites overlap
    const int ts = Scykc5TileManager::TILE_SIZE;
    int pLeft  = m_pPlayer->getPixelCentreX() - ts / 2;
    int pRight  = pLeft + ts;
    int pTop   = m_pPlayer->getPixelCentreY() - ts / 2;
    int pBottom = pTop + ts;

    std::vector<PowerUp*> toCollect;
    for (int i = 0; i < (int)m_pPowerUps.size(); i++)
    {
        PowerUp* pu = m_pPowerUps[i];
        if (!pu) continue;
        int puLeft   = pu->getPixelCentreX() - ts / 2;
        int puRight  = puLeft + ts;
        int puTop    = pu->getPixelCentreY() - ts / 2;
        int puBottom = puTop + ts;

        // AABB overlap test
        bool overlapX = pLeft < puRight  && pRight  > puLeft;
        bool overlapY = pTop  < puBottom && pBottom > puTop;
        if (overlapX && overlapY)
            toCollect.push_back(pu);
    }
    for (int i = 0; i < (int)toCollect.size(); i++)
        collectPowerUp(engine, toCollect[i]);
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
        engine->removeDisplayableObject(b);
        engine->drawableObjectsChanged();
        m_pActiveBombs.erase(std::remove(m_pActiveBombs.begin(), m_pActiveBombs.end(), b), m_pActiveBombs.end());
        delete b;
    }
}
