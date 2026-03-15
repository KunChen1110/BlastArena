#include "header.h"
#include "Scykc5Engine.h"
#include "Player.h"
#include "Bomb.h"
#include "Explosion.h"
#include "Cart.h"

static const char* LEVEL[20] = 
{
    "####################################",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..................................#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#.####.####.####.####.####.####.##.#",
    "#..**..**..**..**..**..**..**..**..#",
    "#..................................#",
    "####################################"
};

Scykc5Engine::Scykc5Engine()
{
    m_iStartTime=getModifiedTime();
}

void Scykc5Engine::virtSetupBackgroundBuffer()
{
    fillBackground(0x800000);

    //draw HUD bar
    drawBackgroundRectangle(0, 0, getWindowWidth() - 1, UI_H+ROOM_MARGIN, 0x000000);
    
    drawBackgroundTriangle(30,20,55,70,80,20,0xFF0000);
    drawBackgroundTriangle(100,20,125,70,150,20,0xFF0000);
    drawBackgroundTriangle(170,20,195,70,220,20,0xFF0000);

    //draw room
    drawBackgroundRectangle(ROOM_LEFT, ROOM_TOP, ROOM_RIGHT, ROOM_BOTTOM, 0x000000);

    //room wall
    drawBackgroundLine(ROOM_LEFT, ROOM_TOP, ROOM_RIGHT, ROOM_TOP, 0xFFFFFF);
    drawBackgroundLine(ROOM_LEFT, ROOM_BOTTOM, ROOM_RIGHT, ROOM_BOTTOM, 0xFFFFFF);
    drawBackgroundLine(ROOM_LEFT, ROOM_TOP, ROOM_LEFT, ROOM_BOTTOM, 0xFFFFFF);
    drawBackgroundLine(ROOM_RIGHT, ROOM_TOP, ROOM_RIGHT, ROOM_BOTTOM, 0xFFFFFF);

    SimpleImage image = ImageManager::loadImage("resources/Board2.png", true);
    image.renderImage(
        getBackgroundSurface(),
        0, 0,
        500, 10,   
        image.getWidth()*20,
        image.getHeight()*10
    );

    m_oTiles.setTopLeftPositionOnScreen(ROOM_LEFT, ROOM_TOP);

    //read the map
    for (int y = 0; y < ROWS; y++)
    {
        for (int x = 0; x < COLS; x++)
        {
            char c = LEVEL[y][x];

            int value=0;
            if (c=='#') value=1; // #  is wall, value = 1,
            else if (c=='*') value=2; // * is destroyable fence, value = 2,
            else value=0; // . is empty path, value = 0, P is player start point, T is target cart, which will be implemented later 

            m_oTiles.setMapValue(x,y,value);
        }
    }
    m_oTiles.drawAllTiles(this, getBackgroundSurface());
}

void Scykc5Engine::virtDrawStringsOnTop()
{
    //display time as string on top
    char buf[128];
    int time= (getModifiedTime() - m_iStartTime) /1000;
	snprintf(buf, sizeof(buf), "Time: %d", time);
    drawForegroundString(250, 20, buf, 0xFFFFFF, NULL);

    char buf1[128];
    snprintf(buf1, sizeof(buf1), "Time: %dms", getModifiedTime() - m_iStartTime);
    drawForegroundString(800, 425, buf1, 0x000000, NULL);
}

void Scykc5Engine::virtDrawStringsUnderneath()
{
    drawBackgroundString(
        300,
        425,
        "Press SPACE to place bomb",
        0x0000FF,
        NULL
    );
}

int Scykc5Engine::virtInitialiseObjects()
{
    drawableObjectsChanged();
    destroyOldObjects(true);

    createObjectArray(4);

    //store object in array, 0 is player, 1 is bomb, 2 is blastTile, 3 is cart
    m_pPlayer = new Player(this, &m_oTiles);
    m_pPlayer->setVisible(true);
    storeObjectInArray(0, m_pPlayer);
    
    m_pBomb = new Bomb(this, &m_oTiles);
    m_pBomb->setVisible(false);
    storeObjectInArray(1, m_pBomb);

    m_pExplosion = new Explosion(this, &m_oTiles);
    m_pExplosion->setVisible(false);
    storeObjectInArray(2, m_pExplosion);

    m_pCart = new Cart(this,&m_oTiles,m_pPlayer,16,9);
    m_pCart->setVisible(true);
    storeObjectInArray(3,m_pCart);
    return 0;
}

void Scykc5Engine::virtMouseDown(int iButton, int iScreenX, int iScreenY)
{
    m_pPlayer->setMousePosition(iScreenX, iScreenY);
}

void Scykc5Engine::tryPlaceBomb(int tileX, int tileY)
{
    if (!m_pBomb) return;

    // if the bomb is visible, which means the player have placed a bomb
    if (m_pBomb->isVisible()) return;

    m_pBomb->placeAt(tileX, tileY);   // place the bomb successfully
}

//when the bomb on (tileX,tileY) explodes, the function will be triggered, the explosion includes (tileX,tileY) and the destroyable and empty tiles next to the tile (cross)
void Scykc5Engine::explodeAt(int tileX, int tileY)
{
    //create the explode list
    std::vector<std::pair<int,int>> blastTiles;
    blastTiles.push_back({tileX, tileY});

    //check and change the tile that is exploded
    const int dx[4] = {1,-1,0,0};
    const int dy[4] = {0,0,1,-1};

    for(int i=0;i<4;i++)
    {
        int nextTileX = tileX + dx[i];
        int nextTileY = tileY + dy[i];

        if(nextTileX<0 || nextTileX>=COLS || nextTileY<0 || nextTileY>=ROWS) continue;
        
        //get the tile that need to be changed
        int value = m_oTiles.getMapValue(nextTileX,nextTileY);

        //if the tile is wall, the tile will not be affected
        if(value == 1) continue;

        //otherwise the tile will be affected
        blastTiles.push_back({nextTileX,nextTileY});

        // if the tile is fence, it will change into empty path
        if(value == 2)
            m_oTiles.setMapValue(nextTileX,nextTileY,0); 
    }

    lockBackgroundForDrawing();
    m_oTiles.drawAllTiles(this, getBackgroundSurface());
    unlockBackgroundForDrawing();

    m_pExplosion->trigger(blastTiles,getModifiedTime()); //trigger the effect of explosion
    redrawDisplay();
}

//collision check
void Scykc5Engine::checkPlayerCartCollision()
{
    if (!m_pPlayer || !m_pCart) return;
    
    bool sameTile = (
        m_pPlayer->getTileX() == m_pCart->getTileX() && 
        m_pPlayer->getTileY() == m_pCart->getTileY()
    );

    bool crossedTilesThisFrame =
        m_pPlayer->getLastMoveTime() == m_pCart->getLastMoveTime() &&
        m_pPlayer->getTileX() == m_pCart->getLastTileX() &&
        m_pPlayer->getTileY() == m_pCart->getLastTileY() &&
        m_pPlayer->getLastTileX() == m_pCart->getTileX() &&
        m_pPlayer->getLastTileY() == m_pCart->getTileY();

    if (sameTile || crossedTilesThisFrame)
        m_pPlayer->resetToStart();

}
