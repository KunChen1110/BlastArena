#pragma once
#include "BaseEngine.h"
#include "Scykc5TileManager.h"
#include <vector>
#include <utility>

class Bomb;
class Explosion;
class Player;
class Cart;

class Scykc5Engine : public BaseEngine
{
public:
    Scykc5Engine();
    void virtSetupBackgroundBuffer() override;
    void virtDrawStringsOnTop() override;
    void virtDrawStringsUnderneath() override;
    void virtMouseDown(int iButton, int iScreenX, int iScreenY) override;
    int virtInitialiseObjects() override;
    void explodeAt(int tileX, int tileY);
    void tryPlaceBomb(int tileX, int tileY);
    void checkPlayerCartCollision();

private:
    int m_iStartTime=0; //game start time

    static const int UI_H = 80;  
    static const int ROOM_MARGIN = 20; 
    static const int TILE_SIZE = 35;
    static const int COLS=36;
    static const int ROWS = 20;

    static const int ROOM_LEFT = ROOM_MARGIN;
    static const int ROOM_TOP  = UI_H + ROOM_MARGIN;
    static const int ROOM_RIGHT = ROOM_LEFT + COLS * TILE_SIZE - 1;
    static const int ROOM_BOTTOM = ROOM_TOP + ROWS * TILE_SIZE - 1;

    Scykc5TileManager m_oTiles;
    Explosion* m_pExplosion;
    Bomb* m_pBomb;
    Player* m_pPlayer;
    Cart* m_pCart;
};
