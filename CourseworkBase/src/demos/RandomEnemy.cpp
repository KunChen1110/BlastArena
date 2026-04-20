#include "header.h"
#include "RandomEnemy.h"
#include "Scykc5TileManager.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include <cstdlib>

RandomEnemy::RandomEnemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
                         int startTileX, int startTileY)
    : Enemy(engine, tiles, player, startTileX, startTileY, 350)
{
    const std::string paths[3] = {
        "resources/enemy1_0.png",
        "resources/enemy1_1.png",
        "resources/enemy1_2.png"
    };
    m_idleAnim.loadFrames(paths);
}

void RandomEnemy::virtDoUpdate(int iCurrentTime)
{
    if (!isVisible() || !m_bAlive) return;
    updatePixelLerp(iCurrentTime);
    if (iCurrentTime < m_lastMoveTime + m_moveIntervalMs) return;

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    int startDir = rand() % 4;
    for (int i = 0; i < 4; i++)
    {
        int d = (startDir + i) % 4;
        int nx = m_tileX + dx[d];
        int ny = m_tileY + dy[d];
        if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) continue;
        int val = m_pTiles->getMapValue(nx, ny);
        if (val == 1 || val == 2) continue;  // blocked
        moveToTile(nx, ny, iCurrentTime);
        // Check if moved onto player
        m_pEngine->checkPlayerCartCollision();
        return;
    }
    // All directions blocked — update time so we retry next interval
    m_lastMoveTime = iCurrentTime;
}
