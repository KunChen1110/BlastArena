#include "header.h"
#include "ChaserEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"

ChaserEnemy::ChaserEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                         int startTileX, int startTileY, const char* spritePath)
    // Fastest enemy: 70px / 300ms = 0.233 px/ms
    : Enemy(engine, tiles, player, startTileX, startTileY, 70.0f / 300.0f)
    , m_lastPlayerTileX(-1)
    , m_lastPlayerTileY(-1)
{
    m_spriteSheet.load(spritePath);
    m_iBombCooldownMs = 2000;  // aggressive: 2s cooldown
}

void ChaserEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);

    // Arrival-gated: wait until lerp finishes before making next decision
    if (m_bMoving) return;

    int pX = m_pPlayer->getTileX();
    int pY = m_pPlayer->getTileY();

    // Priority 1: DODGE — if standing in a bomb's blast zone, run to safety
    if (isInDangerZone())
    {
        std::pair<int,int> safe = findSafeTile();
        if (safe.first >= 0)
        {
            moveToTile(safe.first, safe.second, iCurrentTime);
            return;
        }
    }

    // Priority 2: ATTACK — if player is in bomb range, place bomb and retreat (only if we can escape)
    if (canPlaceBomb(iCurrentTime) && isPlayerInBombRange() && hasSafeEscape())
    {
        requestPlaceBomb(iCurrentTime);
        std::pair<int,int> safe = findSafeTile();
        if (safe.first >= 0)
            moveToTile(safe.first, safe.second, iCurrentTime);
        return;
    }

    if (shouldHoldTacticalPosition(iCurrentTime))
        return;

    // Priority 3: BREAK OUT — move to a reachable bomb spot beside a fence,
    // then bomb it. This prevents corner spawns from pacing forever.
    std::pair<int,int> fenceStep = findStepTowardNearestBombableFence();
    if (fenceStep.first == m_tileX && fenceStep.second == m_tileY)
    {
        if (canPlaceBomb(iCurrentTime) && hasSafeEscape())
        {
            requestPlaceBomb(iCurrentTime);
            std::pair<int,int> safe = findSafeTile();
            if (safe.first >= 0)
                moveToTile(safe.first, safe.second, iCurrentTime);
            return;
        }
    }
    else if (fenceStep.first >= 0 && isSafeToMoveTo(fenceStep.first, fenceStep.second))
    {
        moveToTile(fenceStep.first, fenceStep.second, iCurrentTime);
        return;
    }

    // Priority 4: CLEAR PATH — bomb fence that blocks path (only if we can escape)
    if (canPlaceBomb(iCurrentTime))
    {
        std::pair<int,int> fenceDir = findFenceBlockingPath();
        if ((fenceDir.first != 0 || fenceDir.second != 0) && hasSafeEscape())
        {
            requestPlaceBomb(iCurrentTime);
            std::pair<int,int> safe = findSafeTile();
            if (safe.first >= 0)
                moveToTile(safe.first, safe.second, iCurrentTime);
            return;
        }
    }

    // Priority 5: CHASE — BFS toward player (danger-aware, recompute each step)
    // Always recompute with danger avoidance since bomb positions change constantly
    m_cachedPath = computeBFSPath(m_tileX, m_tileY, pX, pY, true);
    // Fallback to unsafe path if no safe route
    if (m_cachedPath.size() < 2)
        m_cachedPath = computeBFSPath(m_tileX, m_tileY, pX, pY, false);
    m_lastPlayerTileX = pX;
    m_lastPlayerTileY = pY;

    if (m_cachedPath.size() >= 2)
    {
        moveToTile(m_cachedPath[1].first, m_cachedPath[1].second, iCurrentTime);
        m_cachedPath.erase(m_cachedPath.begin());
    }
    else
    {
        // Fallback: any open adjacent tile, prefer safe ones
        const int dx[4] = {1, -1, 0, 0};
        const int dy[4] = {0, 0, 1, -1};
        int fallbackX = -1, fallbackY = -1;
        for (int d = 0; d < 4; d++)
        {
            int nx = m_tileX + dx[d];
            int ny = m_tileY + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            if (isTileWalkableForEnemy(nx, ny))
            {
                if (isSafeToMoveTo(nx, ny))
                {
                    moveToTile(nx, ny, iCurrentTime);
                    return;
                }
                if (fallbackX < 0) { fallbackX = nx; fallbackY = ny; }
            }
        }
        if (fallbackX >= 0)
            moveToTile(fallbackX, fallbackY, iCurrentTime);
    }
}
