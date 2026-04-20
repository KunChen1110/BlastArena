#include "header.h"
#include "PredictorEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include <algorithm>

PredictorEnemy::PredictorEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                               int startTileX, int startTileY)
    : Enemy(engine, tiles, player, startTileX, startTileY, 300)
    , m_lastObsPlayerX(-1)
    , m_lastObsPlayerY(-1)
    , m_playerVX(0)
    , m_playerVY(0)
{
    const std::string paths[3] = {
        "resources/enemy3_0.png",
        "resources/enemy3_1.png",
        "resources/enemy3_2.png"
    };
    m_idleAnim.loadFrames(paths);
}

void PredictorEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);
    if (iCurrentTime < m_lastMoveTime + m_moveIntervalMs) return;

    int pX = m_pPlayer->getTileX();
    int pY = m_pPlayer->getTileY();

    // Observe player velocity
    if (m_lastObsPlayerX >= 0)
    {
        m_playerVX = pX - m_lastObsPlayerX;
        m_playerVY = pY - m_lastObsPlayerY;
    }
    m_lastObsPlayerX = pX;
    m_lastObsPlayerY = pY;

    // BFS distance to player for adaptive lookahead
    std::vector<std::pair<int,int>> directPath = computeBFSPath(m_tileX, m_tileY, pX, pY);
    int dist = (directPath.size() > 0) ? (int)directPath.size() : 5;
    int lookahead = std::min(dist / 2 + 1, 4);  // adaptive, max 4

    // Project player position
    int projX = pX + m_playerVX * lookahead;
    int projY = pY + m_playerVY * lookahead;
    projX = std::max(0, std::min(projX, COLS - 1));
    projY = std::max(0, std::min(projY, ROWS - 1));

    // BFS to projected intercept position
    std::vector<std::pair<int,int>> interceptPath =
        computeBFSPath(m_tileX, m_tileY, projX, projY);

    std::vector<std::pair<int,int>>* pathToUse =
        (interceptPath.size() >= 2) ? &interceptPath : &directPath;

    if (pathToUse->size() >= 2)
    {
        moveToTile((*pathToUse)[1].first, (*pathToUse)[1].second, iCurrentTime);
        m_pEngine->checkPlayerCartCollision();
    }
    else
    {
        // Fallback: try any open adjacent tile
        const int dx[4] = {1, -1, 0, 0};
        const int dy[4] = {0, 0, 1, -1};
        bool moved = false;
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
                moved = true;
                break;
            }
        }
        if (!moved)
            m_lastMoveTime = iCurrentTime;
    }
}
