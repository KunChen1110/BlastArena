#include "header.h"
#include "Player.h"
#include "Scykc5Engine.h"
#include "Scykc5TileManager.h"
#include "RedTintMapping.h"
#include <cmath>

Player::Player(Scykc5Engine* pEngine, Scykc5TileManager* pTiles)
    : DisplayableObject(0, 0, pEngine, pTiles->getTileWidth(), pTiles->getTileHeight())
    , m_pEngine(pEngine)
    , m_pTiles(pTiles)
    , m_spriteSheet(150)
{
    m_spriteSheet.load("resources/game_player_sheet.png");

    m_fDrawX = (float)m_pTiles->getScreenXForTileX(m_startTileX);
    m_fDrawY = (float)m_pTiles->getScreenYForTileY(m_startTileY);
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
    refreshAnchorTile(0);
    setVisible(true);
}

void Player::virtDraw()
{
    if (!isVisible()) return;
    if (!GameplayLogic::shouldDrawDuringHitFlash(
            m_pEngine->getModifiedTime(), m_iFlashUntil, HIT_FLASH_MS))
        return;

    if (m_spriteSheet.isLoaded())
    {
        if (m_pEngine->getModifiedTime() < m_iFlashUntil)
        {
            RedTintMapping mapping(70);
            m_spriteSheet.renderWithMapping(
                m_pEngine->getForegroundSurface(),
                m_iCurrentScreenX,
                m_iCurrentScreenY,
                m_iDrawWidth,
                m_iDrawHeight,
                &mapping);
        }
        else
        {
            m_spriteSheet.render(
                m_pEngine->getForegroundSurface(),
                m_iCurrentScreenX,
                m_iCurrentScreenY,
                m_iDrawWidth,
                m_iDrawHeight);
        }
    }
    else
    {
        m_pEngine->drawForegroundRectangle(
            m_iCurrentScreenX,
            m_iCurrentScreenY,
            m_iCurrentScreenX + m_iDrawWidth - 1,
            m_iCurrentScreenY + m_iDrawHeight - 1,
            0x2E8B57);
    }
}

bool Player::hasVisiblePixelAtScreen(int screenX, int screenY) const
{
    int ox = screenX - m_iCurrentScreenX;
    int oy = screenY - m_iCurrentScreenY;
    if (ox < 0 || oy < 0 || ox >= m_iDrawWidth || oy >= m_iDrawHeight)
        return false;
    if (m_spriteSheet.isLoaded())
        return m_spriteSheet.hasVisiblePixelAtRenderedOffset(ox, oy, m_iDrawWidth, m_iDrawHeight);
    PixelRect feet = GameplayLogic::actorFootCollisionRect(getBoundsRect());
    return (float)screenX >= feet.x && (float)screenX < feet.x + feet.w
        && (float)screenY >= feet.y && (float)screenY < feet.y + feet.h;
}

void Player::resetToStart()
{
    m_fDrawX = (float)m_pTiles->getScreenXForTileX(m_startTileX);
    m_fDrawY = (float)m_pTiles->getScreenYForTileY(m_startTileY);
    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
    m_bMoving = false;
    m_iHealth = MAX_HEALTH;
    m_iInvulnerableUntil = 0;
    m_iFlashUntil = 0;
    m_exemptBombs.clear();
    refreshAnchorTile(0);
    redrawDisplay();
}

bool Player::takeDamage(int iCurrentTime, int amount)
{
    if (m_iHealth <= 0) return false;
    if (iCurrentTime < m_iInvulnerableUntil) return false;
    m_iHealth = GameplayLogic::healthAfterDamage(m_iHealth, amount);
    m_iInvulnerableUntil = iCurrentTime + HIT_INVULN_MS;
    m_iFlashUntil = iCurrentTime + HIT_INVULN_MS;
    redrawDisplay();
    return true;
}

void Player::setMousePosition(int iScreenX, int iScreenY)
{
    (void)iScreenX;
    (void)iScreenY;
}

void Player::addBomb()
{
    m_bombCount++;
}

void Player::addSpeed()
{
    m_fPixelSpeed *= 1.2f;
}

void Player::addPower()
{
    m_bombRange++;
}

void Player::addExemptBomb(int tileX, int tileY)
{
    // Don't add duplicates
    for (std::size_t i = 0; i < m_exemptBombs.size(); ++i)
        if (m_exemptBombs[i].x == tileX && m_exemptBombs[i].y == tileY)
            return;
    GridPos pos = { tileX, tileY };
    m_exemptBombs.push_back(pos);
}

void Player::clearExemptBombs()
{
    m_exemptBombs.clear();
}

bool Player::isBombExempt(int tileX, int tileY) const
{
    for (std::size_t i = 0; i < m_exemptBombs.size(); ++i)
        if (m_exemptBombs[i].x == tileX && m_exemptBombs[i].y == tileY)
            return true;
    return false;
}

void Player::updateExemptBombs()
{
    // Remove exempt bombs that the player's collision rect no longer overlaps.
    // Once the player fully clears a bomb tile, it becomes solid.
    float tileSize = (float)Scykc5TileManager::TILE_SIZE;
    float roomLeft = (float)m_pTiles->getScreenXForTileX(0);
    float roomTop  = (float)m_pTiles->getScreenYForTileY(0);

    PixelRect playerRect = GameplayLogic::actorFootCollisionRect(getBoundsRect());

    for (int i = (int)m_exemptBombs.size() - 1; i >= 0; --i)
    {
        float bombLeft = roomLeft + (float)m_exemptBombs[i].x * tileSize;
        float bombTop  = roomTop  + (float)m_exemptBombs[i].y * tileSize;
        PixelRect bombRect = { bombLeft, bombTop, tileSize, tileSize };

        if (!GameplayLogic::rectsOverlap(playerRect, bombRect))
        {
            // Player has fully left this bomb tile — revoke exemption
            m_exemptBombs.erase(m_exemptBombs.begin() + i);
        }
    }
}

void Player::restoreState(int screenX, int screenY, bool moving, int anchorTileX, int anchorTileY)
{
    m_fDrawX = (float)screenX;
    m_fDrawY = (float)screenY;
    m_iCurrentScreenX = screenX;
    m_iCurrentScreenY = screenY;
    m_bMoving = moving;
    m_anchorTileX = anchorTileX;
    m_anchorTileY = anchorTileY;
    m_lastAnchorTileX = anchorTileX;
    m_lastAnchorTileY = anchorTileY;
}

void Player::virtDoUpdate(int iCurrentTime)
{
    if (m_iLastPixelTime == 0)
    {
        m_iLastPixelTime = iCurrentTime;
        refreshAnchorTile(iCurrentTime);
    }

    int dt = iCurrentTime - m_iLastPixelTime;
    if (dt < 0) dt = 0;
    if (dt > 80) dt = 80;
    m_iLastPixelTime = iCurrentTime;

    if (m_pEngine->isKeyPressed(SDLK_SPACE) && !m_bBombKeyWasDown)
    {
        // Deterministic bomb placement: find the walkable tile whose
        // centre is closest to the player's centre.  We use the same
        // collision-inset rect that governs movement, so every tile in
        // the list is guaranteed to be one the player is truly on.
        GridPos bombTile = getBestBombTile();
        if (bombTile.x >= 0)
            m_pEngine->tryPlaceBomb(bombTile.x, bombTile.y);
    }
    m_bBombKeyWasDown = m_pEngine->isKeyPressed(SDLK_SPACE);

    MovementBias moveBias = currentInputBias();
    float moveX = (float)moveBias.x * m_fPixelSpeed * (float)dt;
    float moveY = (float)moveBias.y * m_fPixelSpeed * (float)dt;
    m_bMoving = (moveX != 0.0f || moveY != 0.0f);

    if (moveBias.y == -1)
        m_spriteSheet.setDirection(SpriteSheet<4,4>::UP);
    else if (moveBias.y == 1)
        m_spriteSheet.setDirection(SpriteSheet<4,4>::DOWN);
    else if (moveBias.x == -1)
        m_spriteSheet.setDirection(SpriteSheet<4,4>::LEFT);
    else if (moveBias.x == 1)
        m_spriteSheet.setDirection(SpriteSheet<4,4>::RIGHT);

    if (m_bMoving && dt > 0)
    {
        float nextX = m_fDrawX + moveX;
        float nextY = m_fDrawY + moveY;
        // Slide speed matches movement speed so corner-rounding feels natural
        float slideAmount = m_fPixelSpeed * (float)dt;
        bool moved = false;

        if (canOccupyPosition(nextX, nextY))
        {
            m_fDrawX = nextX;
            m_fDrawY = nextY;
            moved = true;
        }
        else if (moveBias.x != 0)
        {
            // Moving horizontally but blocked — try to align vertically
            // to the nearest grid row so the player slides around corners
            float tileSize = (float)Scykc5TileManager::TILE_SIZE;
            float roomTop  = (float)m_pTiles->getScreenYForTileY(0);
            float centreY  = m_fDrawY + (float)m_iDrawHeight * 0.5f;
            float relY     = centreY - roomTop;
            float nearestRowCentre = std::floor(relY / tileSize) * tileSize + tileSize * 0.5f + roomTop;
            float offsetY  = nearestRowCentre - centreY;

            // Only slide if close enough to an opening (within half a tile)
            if (std::fabs(offsetY) < tileSize * 0.5f && std::fabs(offsetY) > 0.5f)
            {
                float slideY = (offsetY > 0) ? std::min(slideAmount, offsetY) : std::max(-slideAmount, offsetY);
                if (canOccupyPosition(nextX, m_fDrawY + slideY))
                {
                    m_fDrawX = nextX;
                    m_fDrawY += slideY;
                    moved = true;
                }
            }
        }
        else if (moveBias.y != 0)
        {
            // Moving vertically but blocked — try to align horizontally
            float tileSize = (float)Scykc5TileManager::TILE_SIZE;
            float roomLeft = (float)m_pTiles->getScreenXForTileX(0);
            float centreX  = m_fDrawX + (float)m_iDrawWidth * 0.5f;
            float relX     = centreX - roomLeft;
            float nearestColCentre = std::floor(relX / tileSize) * tileSize + tileSize * 0.5f + roomLeft;
            float offsetX  = nearestColCentre - centreX;

            if (std::fabs(offsetX) < tileSize * 0.5f && std::fabs(offsetX) > 0.5f)
            {
                float slideX = (offsetX > 0) ? std::min(slideAmount, offsetX) : std::max(-slideAmount, offsetX);
                if (canOccupyPosition(m_fDrawX + slideX, nextY))
                {
                    m_fDrawX += slideX;
                    m_fDrawY = nextY;
                    moved = true;
                }
            }
        }

        if (moved)
            m_spriteSheet.update(iCurrentTime);
    }

    m_iCurrentScreenX = (int)m_fDrawX;
    m_iCurrentScreenY = (int)m_fDrawY;
    updateExemptBombs();
    refreshAnchorTile(iCurrentTime);
    redrawDisplay();
}

void Player::virtKeyDown(int iKeyCode)
{
    int index = -1;
    if (iKeyCode == SDLK_UP) index = 0;
    else if (iKeyCode == SDLK_DOWN) index = 1;
    else if (iKeyCode == SDLK_LEFT) index = 2;
    else if (iKeyCode == SDLK_RIGHT) index = 3;
    if (index < 0) return;

    m_bArrowDown[index] = true;
    m_iArrowOrder[index] = m_iNextArrowOrder++;
}

void Player::virtKeyUp(int iKeyCode)
{
    int index = -1;
    if (iKeyCode == SDLK_UP) index = 0;
    else if (iKeyCode == SDLK_DOWN) index = 1;
    else if (iKeyCode == SDLK_LEFT) index = 2;
    else if (iKeyCode == SDLK_RIGHT) index = 3;
    if (index < 0) return;

    m_bArrowDown[index] = false;
}

std::vector<GridPos> Player::getOccupiedTiles() const
{
    return GameplayLogic::occupiedTiles(
        GameplayLogic::actorFootCollisionRect(getBoundsRect()),
        m_pTiles->getScreenXForTileX(0),
        m_pTiles->getScreenYForTileY(0),
        Scykc5TileManager::TILE_SIZE,
        Scykc5TileManager::COLS,
        Scykc5TileManager::ROWS);
}

void Player::refreshAnchorTile(int iCurrentTime)
{
    GridPos anchor = getAnchorTileFromCurrentPosition();
    if (anchor.x != m_anchorTileX || anchor.y != m_anchorTileY)
    {
        m_lastAnchorTileX = m_anchorTileX;
        m_lastAnchorTileY = m_anchorTileY;
        m_anchorTileX = anchor.x;
        m_anchorTileY = anchor.y;
        m_lastMoveTime = iCurrentTime;
    }
    else
    {
        m_anchorTileX = anchor.x;
        m_anchorTileY = anchor.y;
    }
}

bool Player::canOccupyPosition(float nextX, float nextY) const
{
    PixelRect rect = GameplayLogic::actorFootCollisionRect(
        PixelRect{nextX, nextY, (float)m_iDrawWidth, (float)m_iDrawHeight});
    std::vector<GridPos> occupied = GameplayLogic::occupiedTiles(
        rect,
        m_pTiles->getScreenXForTileX(0),
        m_pTiles->getScreenYForTileY(0),
        Scykc5TileManager::TILE_SIZE,
        Scykc5TileManager::COLS,
        Scykc5TileManager::ROWS);

    for (std::size_t i = 0; i < occupied.size(); ++i)
    {
        if (!isTilePassable(occupied[i].x, occupied[i].y))
            return false;
    }
    return true;
}

bool Player::isTilePassable(int tileX, int tileY) const
{
    if (tileX < 0 || tileX >= Scykc5TileManager::COLS || tileY < 0 || tileY >= Scykc5TileManager::ROWS)
        return false;

    int value = m_pTiles->getMapValue(tileX, tileY);
    if (value == Scykc5TileManager::empty || value == Scykc5TileManager::visited)
        return true;
    if (value == Scykc5TileManager::powerup_bomb
        || value == Scykc5TileManager::powerup_speed
        || value == Scykc5TileManager::powerup_power)
        return true;
    if (value == Scykc5TileManager::bomb_tile)
    {
        // Classic Bomberman: player can walk OFF a bomb they just placed,
        // but once fully clear it becomes solid — can't walk back through.
        if (isBombExempt(tileX, tileY))
            return true;
    }
    return false;
}

GridPos Player::getAnchorTileFromCurrentPosition(MovementBias bias) const
{
    PixelRect footRect = GameplayLogic::actorFootCollisionRect(getBoundsRect());
    return GameplayLogic::nearestTileForCentre(
        footRect.x + footRect.w * 0.5f,
        footRect.y + footRect.h * 0.5f,
        m_pTiles->getScreenXForTileX(0),
        m_pTiles->getScreenYForTileY(0),
        Scykc5TileManager::TILE_SIZE,
        Scykc5TileManager::COLS,
        Scykc5TileManager::ROWS,
        bias);
}

MovementBias Player::currentInputBias() const
{
    int bestIndex = -1;
    int bestOrder = -1;
    for (int i = 0; i < 4; ++i)
    {
        if (!m_bArrowDown[i]) continue;
        if (m_iArrowOrder[i] > bestOrder)
        {
            bestOrder = m_iArrowOrder[i];
            bestIndex = i;
        }
    }

    MovementBias bias = {0, 0};
    if (bestIndex == 0) bias.y = -1;
    else if (bestIndex == 1) bias.y = 1;
    else if (bestIndex == 2) bias.x = -1;
    else if (bestIndex == 3) bias.x = 1;
    return bias;
}

GridPos Player::getBestBombTile() const
{
    if (m_anchorTileX >= 0 && m_anchorTileX < Scykc5TileManager::COLS
        && m_anchorTileY >= 0 && m_anchorTileY < Scykc5TileManager::ROWS
        && isTilePassable(m_anchorTileX, m_anchorTileY)
        && m_pTiles->getMapValue(m_anchorTileX, m_anchorTileY) != Scykc5TileManager::bomb_tile)
    {
        return GridPos{m_anchorTileX, m_anchorTileY};
    }

    GridPos centreTile = getAnchorTileFromCurrentPosition();
    if (isTilePassable(centreTile.x, centreTile.y)
        && m_pTiles->getMapValue(centreTile.x, centreTile.y) != Scykc5TileManager::bomb_tile)
    {
        return centreTile;
    }

    // Use the foot collision rect (same rect that governs movement)
    // so we only consider tiles the player truly occupies.
    PixelRect rect = GameplayLogic::actorFootCollisionRect(getBoundsRect());
    std::vector<GridPos> occupied = GameplayLogic::occupiedTiles(
        rect,
        m_pTiles->getScreenXForTileX(0),
        m_pTiles->getScreenYForTileY(0),
        Scykc5TileManager::TILE_SIZE,
        Scykc5TileManager::COLS,
        Scykc5TileManager::ROWS);

    float cx = rect.x + rect.w * 0.5f;
    float cy = rect.y + rect.h * 0.5f;
    float tileSize = (float)Scykc5TileManager::TILE_SIZE;
    float roomLeft = (float)m_pTiles->getScreenXForTileX(0);
    float roomTop  = (float)m_pTiles->getScreenYForTileY(0);

    GridPos best = { -1, -1 };
    float bestDist = 1e9f;

    for (std::size_t i = 0; i < occupied.size(); ++i)
    {
        int tx = occupied[i].x;
        int ty = occupied[i].y;
        // Use isTilePassable (not isWalkable) so exempt bomb tiles are
        // still considered — player can place a bomb on their anchor tile.
        if (!isTilePassable(tx, ty))
            continue;
        // Only place on truly empty tiles (not on existing bombs)
        int val = m_pTiles->getMapValue(tx, ty);
        if (val == Scykc5TileManager::bomb_tile)
            continue;
        // Distance from player centre to tile centre
        float tileCX = roomLeft + (float)tx * tileSize + tileSize * 0.5f;
        float tileCY = roomTop  + (float)ty * tileSize + tileSize * 0.5f;
        float dx = cx - tileCX;
        float dy = cy - tileCY;
        float dist = dx * dx + dy * dy;
        if (dist < bestDist)
        {
            bestDist = dist;
            best = occupied[i];
        }
    }
    return best;
}
