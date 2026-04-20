#include "header.h"
#include "ChaserEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"

ChaserEnemy::ChaserEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                         int startTileX, int startTileY)
    : Enemy(engine, tiles, player, startTileX, startTileY, 280)
    , m_lastPlayerTileX(-1)
    , m_lastPlayerTileY(-1)
{
    const std::string paths[3] = {
        "resources/enemy2_0.png",
        "resources/enemy2_1.png",
        "resources/enemy2_2.png"
    };
    m_idleAnim.loadFrames(paths);
}

void ChaserEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);
    if (iCurrentTime < m_lastMoveTime + m_moveIntervalMs) return;

    int playerTileX = m_pPlayer->getTileX();
    int playerTileY = m_pPlayer->getTileY();

    // Recompute BFS if player moved, no path cached, or path is consumed
    if (playerTileX != m_lastPlayerTileX || playerTileY != m_lastPlayerTileY
        || m_cachedPath.size() <= 1)
    {
        m_cachedPath = computeBFSPath(m_tileX, m_tileY, playerTileX, playerTileY);
        m_lastPlayerTileX = playerTileX;
        m_lastPlayerTileY = playerTileY;
    }

    // path[0] is current position, path[1] is next step
    if (m_cachedPath.size() >= 2)
    {
        moveToTile(m_cachedPath[1].first, m_cachedPath[1].second, iCurrentTime);
        m_cachedPath.erase(m_cachedPath.begin());
        m_pEngine->checkPlayerCartCollision();
    }
    else
    {
        // No path — fallback: try any open adjacent tile
        const int dx[4] = {1, -1, 0, 0};
        const int dy[4] = {0, 0, 1, -1};
        for (int d = 0; d < 4; d++)
        {
            int nx = m_tileX + dx[d];
            int ny = m_tileY + dy[d];
            if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
            int val = m_pTiles->getMapValue(nx, ny);
            if (val != 1 && val != 2)
            {
                moveToTile(nx, ny, iCurrentTime);
                m_pEngine->checkPlayerCartCollision();
                break;
            }
        }
        if (m_lastMoveTime != iCurrentTime)
            m_lastMoveTime = iCurrentTime;
    }
}
