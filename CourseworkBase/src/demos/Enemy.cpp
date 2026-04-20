#include "header.h"
#include "Enemy.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "Player.h"
#include <queue>
#include <map>
#include <algorithm>
#include <cstring>
#include <cmath>

Enemy::Enemy(Scykc5Engine* engine, Scykc5TileManager* tiles, Player* player,
             int startTileX, int startTileY, int moveIntervalMs)
    : DisplayableObject(0, 0, engine, Scykc5TileManager::TILE_SIZE, Scykc5TileManager::TILE_SIZE)
    , m_idleAnim(200)
    , m_pEngine(engine)
    , m_pTiles(tiles)
    , m_pPlayer(player)
    , m_tileX(startTileX)
    , m_tileY(startTileY)
    , m_lastTileX(startTileX)
    , m_lastTileY(startTileY)
    , m_lastMoveTime(0)
    , m_moveIntervalMs(moveIntervalMs)
    , m_bAlive(true)
{
    // Initialize pixel draw position to starting tile
    m_fDrawX   = (float)tiles->getScreenXForTileX(startTileX);
    m_fDrawY   = (float)tiles->getScreenYForTileY(startTileY);
    m_fTargetX = m_fDrawX;
    m_fTargetY = m_fDrawY;
    changeTileToScreen();
}

Enemy::~Enemy()
{
}

// Brightness multipliers for 3-frame idle bob: dim, bright, mid
static const int ANIM_SCALE[3] = { 180, 255, 220 };

void Enemy::virtDraw()
{
    if (!isVisible() || !m_bAlive) return;

    if (m_idleAnim.isLoaded())
    {
        m_idleAnim.currentFrame().renderImageWithMask(
            m_pEngine->getForegroundSurface(),
            0, 0,
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iDrawWidth, m_iDrawHeight,
            0xFF00FF);  // magenta = transparent mask
    }
    else
    {
        // Animate brightness: scale each RGB channel by ANIM_SCALE factor
        unsigned int base = getColor();
        int s = ANIM_SCALE[m_idleAnim.currentIndex()];
        int r = ((int)((base >> 16) & 0xFF) * s) / 255;
        int g = ((int)((base >>  8) & 0xFF) * s) / 255;
        int b = ((int)((base      ) & 0xFF) * s) / 255;
        unsigned int col = ((unsigned int)r << 16) | ((unsigned int)g << 8) | (unsigned int)b;
        m_pEngine->drawForegroundOval(
            m_iCurrentScreenX, m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1,
            m_iCurrentScreenY + m_iDrawHeight - 1,
            col);
    }
}

void Enemy::changeTileToScreen()
{
    // Update pixel target; lerp will advance draw position smoothly
    m_fTargetX = (float)m_pTiles->getScreenXForTileX(m_tileX);
    m_fTargetY = (float)m_pTiles->getScreenYForTileY(m_tileY);
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
}

void Enemy::updatePixelLerp(int iCurrentTime)
{
    int dt = iCurrentTime - m_iLastPixelTime;
    if (dt <= 0 || dt > 200) { m_iLastPixelTime = iCurrentTime; return; }
    m_iLastPixelTime = iCurrentTime;

    float dx   = m_fTargetX - m_fDrawX;
    float dy   = m_fTargetY - m_fDrawY;
    float dist = std::sqrt(dx * dx + dy * dy);
    float step = ENEMY_PIXEL_SPEED * (float)dt;

    if (dist <= step || dist < 0.5f)
    {
        m_fDrawX = m_fTargetX;
        m_fDrawY = m_fTargetY;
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
    m_lastTileX = m_tileX;
    m_lastTileY = m_tileY;
    m_tileX = tx;
    m_tileY = ty;
    m_lastMoveTime = iCurrentTime;
    m_idleAnim.update(iCurrentTime);
    changeTileToScreen();
    redrawDisplay();
}

void Enemy::die()
{
    m_bAlive = false;
    setVisible(false);
    redrawDisplay();
}

std::vector<std::pair<int,int>> Enemy::computeBFSPath(
    int startX, int startY, int goalX, int goalY) const
{
    typedef std::pair<int,int> Pos;

    if (startX == goalX && startY == goalY)
        return std::vector<Pos>();

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    // predecessor map: for each visited tile, where did we come from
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
            // Only walls (1) and fences (2) are impassable
            int val = m_pTiles->getMapValue(nx, ny);
            if (val == 1 || val == 2) continue;
            predecessor[next] = cur;
            if (next == goal) { found = true; break; }
            q.push(next);
        }
    }

    if (!found)
        return std::vector<Pos>();

    // Reconstruct path from goal back to start
    std::vector<Pos> path;
    Pos cur = goal;
    Pos sentinal = std::make_pair(-1, -1);
    while (cur != start)
    {
        path.push_back(cur);
        cur = predecessor[cur];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
