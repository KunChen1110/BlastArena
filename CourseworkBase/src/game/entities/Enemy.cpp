#include "header.h"
#include "Enemy.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "PlayingState.h"
#include "Player.h"
#include "Bomb.h"
#include "RedTintMapping.h"
#include <queue>
#include <map>
#include <algorithm>
#include <cstring>
#include <cmath>

namespace
{
    bool isSolidBlastBlocker(int value)
    {
        return value == Scykc5TileManager::wall
            || value == Scykc5TileManager::stone
            || value == Scykc5TileManager::door_tile;
    }

    bool isBombableObstacle(int value)
    {
        return value == Scykc5TileManager::fence
            || value == Scykc5TileManager::switch_tile;
    }

    bool blocksBlastLine(int value)
    {
        return isSolidBlastBlocker(value) || isBombableObstacle(value);
    }
}

Enemy::Enemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
             int startTileX, int startTileY, float pixelSpeed)
    : DisplayableObject(0, 0, engine, Scykc5TileManager::TILE_SIZE, Scykc5TileManager::TILE_SIZE)
    , m_spriteSheet(200)
    , m_pEngine(engine)
    , m_pTiles(tiles)
    , m_pPlayer(player)
    , m_tileX(startTileX)
    , m_tileY(startTileY)
    , m_targetTileX(startTileX)
    , m_targetTileY(startTileY)
    , m_lastTileX(startTileX)
    , m_lastTileY(startTileY)
    , m_lastMoveTime(0)
    , m_bAlive(true)
    , m_fPixelSpeed(pixelSpeed)
{
    m_fDrawX   = (float)tiles->getScreenXForTileX(startTileX);
    m_fDrawY   = (float)tiles->getScreenYForTileY(startTileY);
    m_fTargetX = m_fDrawX;
    m_fTargetY = m_fDrawY;
    m_bMoving  = false;
    changeTileToScreen();
}

Enemy::~Enemy()
{
}

void Enemy::virtDraw()
{
    if (!isVisible() || !m_bAlive) return;
    if (!GameplayLogic::shouldDrawDuringHitFlash(
            m_pEngine->getModifiedTime(), m_iFlashUntil, HIT_FLASH_MS))
        return;

    if (m_spriteSheet.isLoaded())
    {
        if (m_pEngine->getModifiedTime() < m_iFlashUntil)
        {
            RedTintMapping mapping(72);
            m_spriteSheet.renderWithMapping(
                m_pEngine->getForegroundSurface(),
                m_iCurrentScreenX, m_iCurrentScreenY,
                m_iDrawWidth, m_iDrawHeight,
                &mapping);
        }
        else
        {
            m_spriteSheet.render(
                m_pEngine->getForegroundSurface(),
                m_iCurrentScreenX, m_iCurrentScreenY,
                m_iDrawWidth, m_iDrawHeight);
        }
    }
    else
    {
        unsigned int col = getColor();
        m_pEngine->drawForegroundOval(
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1,
            m_iCurrentScreenY + m_iDrawHeight - 1,
            col);
    }
}

bool Enemy::isTileWalkableForEnemy(int tx, int ty) const
{
    if (tx < 0 || tx >= COLS || ty < 0 || ty >= ROWS) return false;
    int val = m_pTiles->getMapValue(tx, ty);
    if (val == Scykc5TileManager::bomb_tile && isBombExempt(tx, ty))
        return true;
    // Enemies cannot walk through solid tiles, bombable obstacles, or bombs.
    return !isSolidBlastBlocker(val)
        && !isBombableObstacle(val)
        && val != Scykc5TileManager::bomb_tile;
}

bool Enemy::isBombExempt(int tileX, int tileY) const
{
    for (std::size_t i = 0; i < m_exemptBombs.size(); ++i)
        if (m_exemptBombs[i].x == tileX && m_exemptBombs[i].y == tileY)
            return true;
    return false;
}

void Enemy::addExemptBomb(int tileX, int tileY)
{
    for (std::size_t i = 0; i < m_exemptBombs.size(); ++i)
        if (m_exemptBombs[i].x == tileX && m_exemptBombs[i].y == tileY)
            return;
    m_exemptBombs.push_back(GridPos{tileX, tileY});
}

void Enemy::updateExemptBombs()
{
    const float INSET = 10.0f;
    float tileSize = (float)Scykc5TileManager::TILE_SIZE;
    float roomLeft = (float)m_pTiles->getScreenXForTileX(0);
    float roomTop  = (float)m_pTiles->getScreenYForTileY(0);

    float enemyLeft = m_fDrawX + INSET;
    float enemyTop  = m_fDrawY + INSET;
    float enemyW    = (float)m_iDrawWidth  - 2.0f * INSET;
    float enemyH    = (float)m_iDrawHeight - 2.0f * INSET;

    for (int i = (int)m_exemptBombs.size() - 1; i >= 0; --i)
    {
        float bombLeft = roomLeft + (float)m_exemptBombs[i].x * tileSize;
        float bombTop  = roomTop  + (float)m_exemptBombs[i].y * tileSize;

        bool overlapsX = (enemyLeft < bombLeft + tileSize) && (enemyLeft + enemyW > bombLeft);
        bool overlapsY = (enemyTop  < bombTop  + tileSize) && (enemyTop  + enemyH > bombTop);
        if (!overlapsX || !overlapsY)
            m_exemptBombs.erase(m_exemptBombs.begin() + i);
    }
}

float Enemy::getHeatValue(int tx, int ty, const std::vector<BombInfo>& bombs) const
{
    if (!isTileWalkableForEnemy(tx, ty)) return 999.0f;

    float score = 0.0f;

    for (int i = 0; i < (int)bombs.size(); i++)
    {
        int bx = bombs[i].x;
        int by = bombs[i].y;
        int range = bombs[i].range;
        int remainingMs = bombs[i].remainingMs;
        int fuseMs = bombs[i].fuseMs > 0 ? bombs[i].fuseMs : Bomb::FUSE_MS;
        float urgency = remainingMs > 0
            ? ((float)fuseMs - (float)remainingMs) / (float)fuseMs
            : 1.0f;
        if (urgency < 0.15f) urgency = 0.15f;

        // Standing on the bomb itself
        if (tx == bx && ty == by) { score += 100.0f * urgency; continue; }

        // Same column — check vertical blast
        if (tx == bx && std::abs(ty - by) <= range)
        {
            int dy = (ty > by) ? 1 : -1;
            bool clear = true;
            for (int cy = by + dy; cy != ty; cy += dy)
            {
                int val = m_pTiles->getMapValue(bx, cy);
                if (blocksBlastLine(val)) { clear = false; break; }
            }
            if (clear) score += 80.0f * urgency;
        }

        // Same row — check horizontal blast
        if (ty == by && std::abs(tx - bx) <= range)
        {
            int dx = (tx > bx) ? 1 : -1;
            bool clear = true;
            for (int cx = bx + dx; cx != tx; cx += dx)
            {
                int val = m_pTiles->getMapValue(cx, by);
                if (blocksBlastLine(val)) { clear = false; break; }
            }
            if (clear) score += 80.0f * urgency;
        }
    }

    // Dead-end penalty: fewer exits = more risky
    const int ddx[4] = {1, -1, 0, 0};
    const int ddy[4] = {0, 0, 1, -1};
    int exits = 0;
    for (int d = 0; d < 4; d++)
        if (isTileWalkableForEnemy(tx + ddx[d], ty + ddy[d]))
            exits++;
    if (exits <= 1) score += 25.0f;

    return score;
}

void Enemy::changeTileToScreen()
{
    GridPos target = GameplayLogic::tileTopLeft(
        m_targetTileX,
        m_targetTileY,
        m_pTiles->getScreenXForTileX(0),
        m_pTiles->getScreenYForTileY(0),
        Scykc5TileManager::TILE_SIZE);
    m_fTargetX = (float)target.x;
    m_fTargetY = (float)target.y;
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
}

void Enemy::updatePixelLerp(int iCurrentTime)
{
    updateExemptBombs();

    int dt = iCurrentTime - m_iLastPixelTime;
    if (dt <= 0 || dt > 500) { m_iLastPixelTime = iCurrentTime; return; }
    m_iLastPixelTime = iCurrentTime;

    // If the target tile became blocked mid-lerp (e.g. a bomb was placed on it),
    // smoothly reverse back to the starting tile instead of snapping.
    if (m_bMoving && (m_targetTileX != m_tileX || m_targetTileY != m_tileY))
    {
        if (!isTileWalkableForEnemy(m_targetTileX, m_targetTileY))
        {
            // Redirect the lerp back to the starting tile (smooth reverse)
            m_targetTileX = m_tileX;
            m_targetTileY = m_tileY;
            m_fTargetX = (float)m_pTiles->getScreenXForTileX(m_tileX);
            m_fTargetY = (float)m_pTiles->getScreenYForTileY(m_tileY);
        }
    }

    float dx   = m_fTargetX - m_fDrawX;
    float dy   = m_fTargetY - m_fDrawY;
    float dist = std::sqrt(dx * dx + dy * dy);
    float step = m_fPixelSpeed * (float)dt;

    if (dist <= step || dist < 0.5f)
    {
        m_fDrawX  = m_fTargetX;
        m_fDrawY  = m_fTargetY;
        m_tileX   = m_targetTileX;
        m_tileY   = m_targetTileY;
        m_bMoving = false;
    }
    else
    {
        m_fDrawX += dx / dist * step;
        m_fDrawY += dy / dist * step;
    }

    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
}

void Enemy::moveToTile(int tx, int ty, int iCurrentTime)
{
    // Pre-check: don't start a move into a blocked tile
    if (!isTileWalkableForEnemy(tx, ty))
        return;
    if (shouldStayInsteadOfMovingTo(tx, ty))
        return;

    int dx = tx - m_tileX;
    int dy = ty - m_tileY;
    if (dy > 0)      m_spriteSheet.setDirection(SpriteSheet<4,4>::DOWN);
    else if (dy < 0) m_spriteSheet.setDirection(SpriteSheet<4,4>::UP);
    else if (dx < 0) m_spriteSheet.setDirection(SpriteSheet<4,4>::LEFT);
    else if (dx > 0) m_spriteSheet.setDirection(SpriteSheet<4,4>::RIGHT);

    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;
    m_targetTileX = tx;
    m_targetTileY = ty;
    m_lastMoveTime = iCurrentTime;
    m_bMoving = true;
    m_spriteSheet.update(iCurrentTime);
    changeTileToScreen();
    redrawDisplay();
}

void Enemy::restoreState(int tileX, int tileY, int targetTileX, int targetTileY, int screenX, int screenY, bool moving)
{
    m_tileX = tileX;
    m_tileY = tileY;
    m_targetTileX = targetTileX;
    m_targetTileY = targetTileY;
    m_lastTileX = tileX;
    m_lastTileY = tileY;
    m_fDrawX = (float)screenX;
    m_fDrawY = (float)screenY;
    m_fTargetX = (float)m_pTiles->getScreenXForTileX(targetTileX);
    m_fTargetY = (float)m_pTiles->getScreenYForTileY(targetTileY);
    m_iCurrentScreenX = screenX;
    m_iCurrentScreenY = screenY;
    m_bMoving = moving && (tileX != targetTileX || tileY != targetTileY);
    if (m_bAlive && m_iHealth <= 0)
        m_iHealth = MAX_HEALTH;
}

void Enemy::die()
{
    m_bAlive = false;
    m_iHealth = 0;
    setVisible(false);
    redrawDisplay();
}

bool Enemy::takeDamage(int iCurrentTime, int amount)
{
    if (!m_bAlive || m_iHealth <= 0) return false;
    if (iCurrentTime < m_iInvulnerableUntil) return false;
    m_iHealth = GameplayLogic::healthAfterDamage(m_iHealth, amount);
    m_iInvulnerableUntil = iCurrentTime + HIT_INVULN_MS;
    m_iFlashUntil = iCurrentTime + HIT_INVULN_MS;
    redrawDisplay();
    return true;
}

void Enemy::setHealth(int health)
{
    m_iHealth = GameplayLogic::visibleHeartCount(health, MAX_HEALTH);
    if (m_iHealth <= 0)
        die();
}

void Enemy::applyDifficultyTuning(int speedPercent, int bombCooldownPercent)
{
    if (speedPercent < 1) speedPercent = 1;
    if (bombCooldownPercent < 1) bombCooldownPercent = 1;
    m_fPixelSpeed = m_fPixelSpeed * (float)speedPercent / 100.0f;
    m_iBombCooldownMs = m_iBombCooldownMs * bombCooldownPercent / 100;
}

bool Enemy::canPlaceBomb(int iCurrentTime) const
{
    if (iCurrentTime - m_iLastBombTime < m_iBombCooldownMs) return false;
    if (m_pTiles->getMapValue(m_tileX, m_tileY) == Scykc5TileManager::bomb_tile) return false;
    return true;
}

void Enemy::requestPlaceBomb(int iCurrentTime)
{
    m_iLastBombTime = iCurrentTime;
    m_iHoldUntilTime = std::max(m_iHoldUntilTime, iCurrentTime + Bomb::FUSE_MS + 250);
    m_pEngine->enemyPlaceBomb(m_tileX, m_tileY, m_iBombRange);
    addExemptBomb(m_tileX, m_tileY);
}

bool Enemy::shouldHoldTacticalPosition(int iCurrentTime) const
{
    return GameplayLogic::shouldHoldPosition(iCurrentTime, m_iHoldUntilTime, isInDangerZone(), m_bMoving);
}

bool Enemy::shouldWaitOutNearbyExplosion() const
{
    std::vector<BombInfo> bombs = fetchBombs();
    if (bombs.empty())
        return false;
    if (isTileDangerous(m_tileX, m_tileY, bombs))
        return false;

    bool imminent = false;
    for (int i = 0; i < (int)bombs.size(); ++i)
        if (bombs[i].remainingMs <= 1100)
            imminent = true;
    if (!imminent)
        return false;

    float currentHeat = getHeatValue(m_tileX, m_tileY, bombs);
    float bestMoveHeat = 999.0f;
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    for (int d = 0; d < 4; ++d)
    {
        int nx = m_tileX + dx[d];
        int ny = m_tileY + dy[d];
        if (!isTileWalkableForEnemy(nx, ny)) continue;
        if (isTileDangerous(nx, ny, bombs)) continue;
        bestMoveHeat = std::min(bestMoveHeat, getHeatValue(nx, ny, bombs));
    }

    return currentHeat <= bestMoveHeat + 0.1f;
}

bool Enemy::shouldStayInsteadOfMovingTo(int tx, int ty) const
{
    if (tx == m_tileX && ty == m_tileY)
        return false;

    std::vector<BombInfo> bombs = fetchBombs();
    if (bombs.empty())
        return false;
    if (isTileDangerous(m_tileX, m_tileY, bombs))
        return false;

    bool imminent = false;
    for (int i = 0; i < (int)bombs.size(); ++i)
        if (bombs[i].remainingMs <= 1100)
            imminent = true;
    if (!imminent)
        return false;

    float currentHeat = getHeatValue(m_tileX, m_tileY, bombs);
    float targetHeat = getHeatValue(tx, ty, bombs);
    return targetHeat >= currentHeat - 0.1f;
}

bool Enemy::isPlayerInBombRange() const
{
    int px = m_pPlayer->getTileX();
    int py = m_pPlayer->getTileY();

    if (px != m_tileX && py != m_tileY) return false;

    int dist = std::abs(px - m_tileX) + std::abs(py - m_tileY);
    if (dist > m_iBombRange) return false;

    int dx = (px > m_tileX) ? 1 : (px < m_tileX) ? -1 : 0;
    int dy = (py > m_tileY) ? 1 : (py < m_tileY) ? -1 : 0;
    int cx = m_tileX + dx;
    int cy = m_tileY + dy;
    while (cx != px || cy != py)
    {
        int val = m_pTiles->getMapValue(cx, cy);
        if (blocksBlastLine(val))
            return false;
        cx += dx;
        cy += dy;
    }
    return true;
}

std::pair<int,int> Enemy::findFenceBlockingPath() const
{
    // Use BFS through bombable obstacles to find the shortest conceptual path.
    // If the first such obstacle is adjacent, return direction to it.
    typedef std::pair<int,int> Pos;
    std::vector<Pos> fullPath = computeBFSPathThroughFences(
        m_tileX, m_tileY, m_pPlayer->getTileX(), m_pPlayer->getTileY());

    if (fullPath.size() < 2) return std::make_pair(0, 0);

    // Walk path and find first bombable obstacle.
    for (int i = 1; i < (int)fullPath.size(); i++)
    {
        int val = m_pTiles->getMapValue(fullPath[i].first, fullPath[i].second);
        if (isBombableObstacle(val))
        {
            // Is this obstacle adjacent to our current position?
            int fdx = fullPath[i].first  - m_tileX;
            int fdy = fullPath[i].second - m_tileY;
            if (std::abs(fdx) + std::abs(fdy) == 1)
                return std::make_pair(fdx, fdy);
            else
                return std::make_pair(0, 0); // obstacle exists but not adjacent
        }
        if (isSolidBlastBlocker(val)) break;
    }
    return std::make_pair(0, 0);
}

std::pair<int,int> Enemy::findStepTowardNearestBombableFence() const
{
    typedef std::pair<int,int> Pos;
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    auto hasAdjacentBombableObstacle = [&](int x, int y) -> bool
    {
        for (int d = 0; d < 4; ++d)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            if (isBombableObstacle(m_pTiles->getMapValue(nx, ny)))
                return true;
        }
        return false;
    };

    if (hasAdjacentBombableObstacle(m_tileX, m_tileY))
        return std::make_pair(m_tileX, m_tileY);

    std::queue<Pos> q;
    std::map<Pos, Pos> pred;
    Pos start = std::make_pair(m_tileX, m_tileY);
    pred[start] = std::make_pair(-1, -1);
    q.push(start);

    while (!q.empty())
    {
        Pos cur = q.front();
        q.pop();

        if (cur != start && hasAdjacentBombableObstacle(cur.first, cur.second))
        {
            Pos step = cur;
            while (pred[step] != start)
                step = pred[step];
            return step;
        }

        for (int d = 0; d < 4; ++d)
        {
            int nx = cur.first + dx[d];
            int ny = cur.second + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            if (!isTileWalkableForEnemy(nx, ny)) continue;
            Pos next = std::make_pair(nx, ny);
            if (pred.count(next)) continue;
            pred[next] = cur;
            q.push(next);
        }
    }

    return std::make_pair(-1, -1);
}

std::pair<int,int> Enemy::chooseFallbackStep(bool preferSafe) const
{
    struct Candidate
    {
        int x;
        int y;
        bool safe;
        bool backtrack;
    };

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    int startDir = std::abs(m_tileX * 3 + m_tileY * 5 + m_lastMoveTime / 250) % 4;

    std::vector<Candidate> candidates;
    for (int i = 0; i < 4; ++i)
    {
        int d = (startDir + i) % 4;
        int nx = m_tileX + dx[d];
        int ny = m_tileY + dy[d];
        if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
        if (!isTileWalkableForEnemy(nx, ny)) continue;

        Candidate c;
        c.x = nx;
        c.y = ny;
        c.safe = isSafeToMoveTo(nx, ny);
        c.backtrack = (nx == m_lastTileX && ny == m_lastTileY);
        candidates.push_back(c);
    }

    if (candidates.empty())
        return std::make_pair(-1, -1);

    for (int pass = 0; pass < 4; ++pass)
    {
        bool requireSafe = preferSafe && pass < 2;
        bool avoidBacktrack = pass == 0 || pass == 1;
        for (std::size_t i = 0; i < candidates.size(); ++i)
        {
            if (requireSafe && !candidates[i].safe) continue;
            if (avoidBacktrack && candidates[i].backtrack && candidates.size() > 1) continue;
            return std::make_pair(candidates[i].x, candidates[i].y);
        }
    }

    return std::make_pair(candidates[0].x, candidates[0].y);
}

// Fetch active bomb data from the engine
std::vector<BombInfo> Enemy::fetchBombs() const
{
    PlayingState* ps = m_pEngine->getPlayingState();
    if (!ps) return std::vector<BombInfo>();
    return ps->getActiveBombInfo(m_pEngine->getModifiedTime());
}

// Helper: check if tile (tx,ty) is in the blast zone of any bomb in the list
bool Enemy::isTileDangerous(int tx, int ty,
                            const std::vector<BombInfo>& bombs) const
{
    for (int i = 0; i < (int)bombs.size(); i++)
    {
        int bx = bombs[i].x;
        int by = bombs[i].y;
        int range = bombs[i].range;

        // Standing on the bomb itself
        if (tx == bx && ty == by) return true;

        // Same column — check vertical blast
        if (tx == bx && std::abs(ty - by) <= range)
        {
            int dy = (ty > by) ? 1 : -1;
            bool clear = true;
            for (int cy = by + dy; cy != ty; cy += dy)
            {
                int val = m_pTiles->getMapValue(bx, cy);
                if (blocksBlastLine(val)) { clear = false; break; }
            }
            if (clear) return true;
        }

        // Same row — check horizontal blast
        if (ty == by && std::abs(tx - bx) <= range)
        {
            int dx = (tx > bx) ? 1 : -1;
            bool clear = true;
            for (int cx = bx + dx; cx != tx; cx += dx)
            {
                int val = m_pTiles->getMapValue(cx, by);
                if (blocksBlastLine(val)) { clear = false; break; }
            }
            if (clear) return true;
        }
    }
    return false;
}

bool Enemy::isInDangerZone() const
{
    std::vector<BombInfo> bombs = fetchBombs();
    return isTileDangerous(m_tileX, m_tileY, bombs);
}

// Quick check: is moving to (tx,ty) safe from all current bombs?
bool Enemy::isSafeToMoveTo(int tx, int ty) const
{
    std::vector<BombInfo> bombs = fetchBombs();
    return !isTileDangerous(tx, ty, bombs);
}

std::pair<int,int> Enemy::findSafeTile() const
{
    typedef std::pair<int,int> Pos;
    const int ddx[4] = {1, -1, 0, 0};
    const int ddy[4] = {0, 0, 1, -1};

    std::vector<BombInfo> bombs = fetchBombs();
    float currentHeat = getHeatValue(m_tileX, m_tileY, bombs);

    // Greedy: prefer an immediately safe adjacent tile with the lowest heat.
    float bestSafeHeat = 999.0f;
    int bestSafeX = -1, bestSafeY = -1;
    for (int d = 0; d < 4; d++)
    {
        int nx = m_tileX + ddx[d];
        int ny = m_tileY + ddy[d];
        if (!isTileWalkableForEnemy(nx, ny)) continue;
        if (isTileDangerous(nx, ny, bombs)) continue;
        float h = getHeatValue(nx, ny, bombs);
        if (h < bestSafeHeat)
        {
            bestSafeHeat = h;
            bestSafeX = nx;
            bestSafeY = ny;
        }
    }
    if (bestSafeX >= 0)
        return std::make_pair(bestSafeX, bestSafeY);

    // Fallback: BFS to find any safe tile reachable from here
    std::queue<Pos> q;
    bool visited[18][10];
    memset(visited, 0, sizeof(visited));

    q.push(std::make_pair(m_tileX, m_tileY));
    visited[m_tileX][m_tileY] = true;

    std::map<Pos, Pos> pred;
    pred[std::make_pair(m_tileX, m_tileY)] = std::make_pair(-1, -1);

    while (!q.empty())
    {
        Pos cur = q.front();
        q.pop();

        bool safe = !isTileDangerous(cur.first, cur.second, bombs);

        if (safe && (cur.first != m_tileX || cur.second != m_tileY))
        {
            Pos step = cur;
            while (pred[step].first != m_tileX || pred[step].second != m_tileY)
                step = pred[step];
            return step;
        }

        for (int d = 0; d < 4; d++)
        {
            int nx = cur.first + ddx[d];
            int ny = cur.second + ddy[d];
            if (!isTileWalkableForEnemy(nx, ny)) continue;
            if (visited[nx][ny]) continue;
            visited[nx][ny] = true;
            pred[std::make_pair(nx, ny)] = cur;
            q.push(std::make_pair(nx, ny));
        }
    }

    // No fully safe route was found. As a last resort, move to the least-bad
    // adjacent tile instead of choosing a dangerous tile before BFS has run.
    float fallbackHeat = currentHeat;
    int fallbackX = -1, fallbackY = -1;
    for (int d = 0; d < 4; d++)
    {
        int nx = m_tileX + ddx[d];
        int ny = m_tileY + ddy[d];
        if (!isTileWalkableForEnemy(nx, ny)) continue;
        float h = getHeatValue(nx, ny, bombs);
        if (h < fallbackHeat)
        {
            fallbackHeat = h;
            fallbackX = nx;
            fallbackY = ny;
        }
    }

    return std::make_pair(fallbackX, fallbackY);
}

// Pre-check: if we place a bomb here, can we reach a safe tile within
// a limited number of steps (based on bomb fuse time and our speed)?
bool Enemy::hasSafeEscape() const
{
    typedef std::pair<int,int> Pos;
    const int ddx[4] = {1, -1, 0, 0};
    const int ddy[4] = {0, 0, 1, -1};

    // Get current bombs and add a simulated bomb at our position
    std::vector<BombInfo> bombs = fetchBombs();
    BombInfo myBomb;
    myBomb.x = m_tileX;
    myBomb.y = m_tileY;
    myBomb.range = m_iBombRange;
    myBomb.remainingMs = Bomb::FUSE_MS;
    myBomb.fuseMs = Bomb::FUSE_MS;
    bombs.push_back(myBomb);

    // How many tiles can we move within the bomb fuse time.
    // Each tile is TILE_SIZE pixels, speed is m_fPixelSpeed px/ms
    // Add a small safety margin (80% of theoretical max)
    float msPerTile = (float)Scykc5TileManager::TILE_SIZE / m_fPixelSpeed;
    int maxSteps = (int)(2500.0f * 0.8f / msPerTile);
    if (maxSteps < 1) maxSteps = 1;

    // BFS from current position with depth limit
    std::queue<std::pair<Pos, int>> q;  // (position, depth)
    bool visited[18][10];
    memset(visited, 0, sizeof(visited));

    q.push(std::make_pair(std::make_pair(m_tileX, m_tileY), 0));
    visited[m_tileX][m_tileY] = true;

    while (!q.empty())
    {
        Pos cur = q.front().first;
        int depth = q.front().second;
        q.pop();

        if (!isTileDangerous(cur.first, cur.second, bombs)
            && (cur.first != m_tileX || cur.second != m_tileY))
        {
            return true;
        }

        if (depth >= maxSteps) continue;  // Don't explore further

        for (int d = 0; d < 4; d++)
        {
            int nx = cur.first + ddx[d];
            int ny = cur.second + ddy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            if (visited[nx][ny]) continue;
            // Allow walking through our own tile (where simulated bomb is),
            // block everything else that's not walkable
            if (nx == m_tileX && ny == m_tileY)
            { /* always allow start tile */ }
            else if (!isTileWalkableForEnemy(nx, ny))
                continue;
            visited[nx][ny] = true;
            q.push(std::make_pair(std::make_pair(nx, ny), depth + 1));
        }
    }

    return false;
}

std::vector<std::pair<int,int>> Enemy::computeBFSPath(
    int startX, int startY, int goalX, int goalY,
    bool avoidDanger) const
{
    typedef std::pair<int,int> Pos;

    if (startX == goalX && startY == goalY)
        return std::vector<Pos>();

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    // Fetch bomb info if we need danger avoidance
    std::vector<BombInfo> bombs;
    if (avoidDanger)
        bombs = fetchBombs();

    std::map<Pos, Pos> predecessor;
    std::queue<Pos> q;

    Pos start = std::make_pair(startX, startY);
    Pos goal  = std::make_pair(goalX, goalY);

    predecessor[start] = std::make_pair(-1, -1);
    q.push(start);

    bool found = false;
    while (!q.empty() && !found)
    {
        Pos cur = q.front();
        q.pop();
        for (int d = 0; d < 4; d++)
        {
            int nx = cur.first  + dx[d];
            int ny = cur.second + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            Pos next = std::make_pair(nx, ny);
            if (predecessor.count(next)) continue;
            if (!isTileWalkableForEnemy(nx, ny)) continue;
            // Avoid tiles in bomb blast zones when requested
            if (avoidDanger && isTileDangerous(nx, ny, bombs)) continue;
            predecessor[next] = cur;
            if (next == goal) { found = true; break; }
            q.push(next);
        }
    }

    if (!found)
        return std::vector<Pos>();

    std::vector<Pos> path;
    Pos cur = goal;
    while (cur != start)
    {
        path.push_back(cur);
        cur = predecessor[cur];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<std::pair<int,int>> Enemy::computeBFSPathThroughFences(
    int startX, int startY, int goalX, int goalY) const
{
    typedef std::pair<int,int> Pos;

    if (startX == goalX && startY == goalY)
        return std::vector<Pos>();

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    std::map<Pos, Pos> predecessor;
    std::queue<Pos> q;

    Pos start = std::make_pair(startX, startY);
    Pos goal  = std::make_pair(goalX, goalY);

    predecessor[start] = std::make_pair(-1, -1);
    q.push(start);

    bool found = false;
    while (!q.empty() && !found)
    {
        Pos cur = q.front();
        q.pop();
        for (int d = 0; d < 4; d++)
        {
            int nx = cur.first  + dx[d];
            int ny = cur.second + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            Pos next = std::make_pair(nx, ny);
            if (predecessor.count(next)) continue;
            int val = m_pTiles->getMapValue(nx, ny);
            // Solid tiles and bombs block; bombable obstacles are crossed
            // conceptually so AI can choose where to bomb them.
            if (isSolidBlastBlocker(val) || val == Scykc5TileManager::bomb_tile) continue;
            predecessor[next] = cur;
            if (next == goal) { found = true; break; }
            q.push(next);
        }
    }

    if (!found)
        return std::vector<Pos>();

    std::vector<Pos> path;
    Pos cur = goal;
    while (cur != start)
    {
        path.push_back(cur);
        cur = predecessor[cur];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
