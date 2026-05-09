#include "header.h"
#include "PredictorEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include <algorithm>

PredictorEnemy::PredictorEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                               int startTileX, int startTileY, const char* spritePath)
    // Medium speed: 70px / 350ms = 0.2 px/ms
    : Enemy(engine, tiles, player, startTileX, startTileY, 70.0f / 350.0f)
    , m_lastObsPlayerX(-1)
    , m_lastObsPlayerY(-1)
    , m_playerVX(0)
    , m_playerVY(0)
{
    m_spriteSheet.load(spritePath);
    m_iBombCooldownMs = 3000;  // tactical: 3s cooldown
}

void PredictorEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);

    // Arrival-gated
    if (m_bMoving) return;

    int pX = m_pPlayer->getTileX();
    int pY = m_pPlayer->getTileY();

    // Observe player velocity (computed each time we make a decision)
    if (m_lastObsPlayerX >= 0)
    {
        m_playerVX = pX - m_lastObsPlayerX;
        m_playerVY = pY - m_lastObsPlayerY;
    }
    m_lastObsPlayerX = pX;
    m_lastObsPlayerY = pY;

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

    // Priority 3: BREAK OUT — first reach a cell where a fence can be bombed.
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

    // Priority 5: INTERCEPT — predict where the player is heading (danger-aware)
    std::vector<std::pair<int,int>> directPath = computeBFSPath(m_tileX, m_tileY, pX, pY, true);
    if (directPath.size() < 2)
        directPath = computeBFSPath(m_tileX, m_tileY, pX, pY, false);

    int dist = (directPath.size() > 0) ? (int)directPath.size() : 5;
    int lookahead = std::min(dist / 2 + 1, 4);

    int projX = pX + m_playerVX * lookahead;
    int projY = pY + m_playerVY * lookahead;
    projX = std::max(0, std::min(projX, COLS - 1));
    projY = std::max(0, std::min(projY, ROWS - 1));

    std::vector<std::pair<int,int>> goals;
    if (m_playerVX != 0 || m_playerVY != 0)
    {
        // Aim for a side cell around the projected position. This creates a
        // pincer feel instead of making the predictor queue behind the chaser.
        goals.push_back(std::make_pair(
            std::max(0, std::min(projX - m_playerVY, COLS - 1)),
            std::max(0, std::min(projY + m_playerVX, ROWS - 1))));
        goals.push_back(std::make_pair(
            std::max(0, std::min(projX + m_playerVY, COLS - 1)),
            std::max(0, std::min(projY - m_playerVX, ROWS - 1))));
    }
    else
    {
        goals.push_back(std::make_pair(std::max(0, pX - 1), pY));
        goals.push_back(std::make_pair(std::min(COLS - 1, pX + 1), pY));
        goals.push_back(std::make_pair(pX, std::max(0, pY - 1)));
        goals.push_back(std::make_pair(pX, std::min(ROWS - 1, pY + 1)));
    }
    goals.push_back(std::make_pair(projX, projY));

    std::vector<std::pair<int,int>> bestPath;
    for (std::size_t i = 0; i < goals.size(); ++i)
    {
        std::vector<std::pair<int,int>> candidate =
            computeBFSPath(m_tileX, m_tileY, goals[i].first, goals[i].second, true);
        if (candidate.size() < 2)
            candidate = computeBFSPath(m_tileX, m_tileY, goals[i].first, goals[i].second, false);
        if (candidate.size() >= 2 && (bestPath.empty() || candidate.size() < bestPath.size()))
            bestPath = candidate;
    }

    std::vector<std::pair<int,int>>* pathToUse =
        (bestPath.size() >= 2) ? &bestPath : &directPath;

    if (pathToUse->size() >= 2)
    {
        moveToTile((*pathToUse)[1].first, (*pathToUse)[1].second, iCurrentTime);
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
