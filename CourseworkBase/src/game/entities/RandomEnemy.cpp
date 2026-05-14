#include "header.h"
#include "RandomEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include <cstdlib>

RandomEnemy::RandomEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                         int startTileX, int startTileY, const char* spritePath)
    // Slowest enemy: 70px / 400ms = 0.175 px/ms
    : Enemy(engine, tiles, player, startTileX, startTileY, 70.0f / 400.0f)
{
    m_spriteSheet.load(spritePath);
    m_iBombCooldownMs = 4000;  // 4s cooldown
}

void RandomEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);

    // Arrival-gated
    if (m_bMoving) return;

    int pX = m_pPlayer->getTileX();
    int pY = m_pPlayer->getTileY();
    int distanceToPlayer = GameplayLogic::manhattanDistance(GridPos{m_tileX, m_tileY}, GridPos{pX, pY});

    // Priority 1: DODGE
    if (isInDangerZone())
    {
        std::pair<int,int> safe = findSafeTile();
        if (safe.first >= 0)
        {
            moveToTile(safe.first, safe.second, iCurrentTime);
            return;
        }
    }

    // Priority 2: ATTACK — bomb player if in range (only if we can escape)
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
    if (shouldWaitOutNearbyExplosion())
        return;

    // Priority 3: BREAK OUT — random enemies can still open nearby walls,
    // but they do not use this as a full-map chase objective.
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
    else if (distanceToPlayer > 5 && fenceStep.first >= 0 && isSafeToMoveTo(fenceStep.first, fenceStep.second))
    {
        moveToTile(fenceStep.first, fenceStep.second, iCurrentTime);
        return;
    }

    // Priority 4: CLEAR PATH — bomb fence if it blocks path to player (only if we can escape)
    if (canPlaceBomb(iCurrentTime) && distanceToPlayer <= 7)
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

    // Priority 5: WANDER unless the player is close. This keeps the "random"
    // enemy from collapsing into the same pursuit line as the smarter enemies.
    if (distanceToPlayer > 5)
    {
        std::pair<int,int> fallback = chooseFallbackStep(true);
        if (fallback.first >= 0)
        {
            moveToTile(fallback.first, fallback.second, iCurrentTime);
            return;
        }
    }

    // Priority 6: CHASE — BFS path to player (avoid bomb blast zones)
    std::vector<std::pair<int,int>> path = computeBFSPath(m_tileX, m_tileY, pX, pY, true);
    // Fallback to unsafe path if no safe route exists
    if (path.size() < 2)
        path = computeBFSPath(m_tileX, m_tileY, pX, pY, false);

    if (path.size() >= 2)
    {
        moveToTile(path[1].first, path[1].second, iCurrentTime);
    }
    else
    {
        std::pair<int,int> fallback = chooseFallbackStep(true);
        if (fallback.first >= 0)
            moveToTile(fallback.first, fallback.second, iCurrentTime);
    }
}
