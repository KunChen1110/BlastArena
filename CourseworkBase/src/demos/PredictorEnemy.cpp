#include "header.h"
#include "PredictorEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include <algorithm>

PredictorEnemy::PredictorEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                               int startTileX, int startTileY)
    // Medium speed: 70px / 350ms = 0.2 px/ms
    : Enemy(engine, tiles, player, startTileX, startTileY, 70.0f / 350.0f)
    , m_lastObsPlayerX(-1)
    , m_lastObsPlayerY(-1)
    , m_playerVX(0)
    , m_playerVY(0)
{
    m_spriteSheet.load("resources/enemy3_sheet.png");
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

    // Priority 3: CLEAR PATH — bomb fence that blocks path (only if we can escape)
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

    // Priority 4: INTERCEPT — predict where the player is heading (danger-aware)
    std::vector<std::pair<int,int>> directPath = computeBFSPath(m_tileX, m_tileY, pX, pY, true);
    if (directPath.size() < 2)
        directPath = computeBFSPath(m_tileX, m_tileY, pX, pY, false);

    int dist = (directPath.size() > 0) ? (int)directPath.size() : 5;
    int lookahead = std::min(dist / 2 + 1, 4);

    int projX = pX + m_playerVX * lookahead;
    int projY = pY + m_playerVY * lookahead;
    projX = std::max(0, std::min(projX, COLS - 1));
    projY = std::max(0, std::min(projY, ROWS - 1));

    // Try intercept path first (danger-aware), fall back to direct chase
    std::vector<std::pair<int,int>> interceptPath =
        computeBFSPath(m_tileX, m_tileY, projX, projY, true);
    if (interceptPath.size() < 2)
        interceptPath = computeBFSPath(m_tileX, m_tileY, projX, projY, false);

    std::vector<std::pair<int,int>>* pathToUse =
        (interceptPath.size() >= 2) ? &interceptPath : &directPath;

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
