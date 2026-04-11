#pragma once
#include "GameState.h"
#include "DrawingSurface.h"

// Number of animated overlay surfaces for the pulsing border effect
static const int MENU_ANIM_SURFACES = 4;

class MenuState : public GameState
{
public:
    MenuState();
    ~MenuState();

    void onEnter(Scykc5Engine* engine) override;
    void onExit(Scykc5Engine* engine) override;
    void drawBackground(Scykc5Engine* engine) override;
    void drawHUD(Scykc5Engine* engine) override;
    void drawUnderneath(Scykc5Engine* engine) override;
    int  setupObjects(Scykc5Engine* engine) override;
    void onKeyDown(Scykc5Engine* engine, int iKeyCode) override;
    void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) override;
    void update(Scykc5Engine* engine, int iCurrentTime) override;

private:
    // Multiple DrawingSurface objects for animated border/overlay
    DrawingSurface* m_pAnimSurfaces[MENU_ANIM_SURFACES];
    int  m_iCurrentSurface = 0;
    int  m_iLastSurfaceSwitch = 0;
    int  m_iScrollOffset = 0;
    int  m_iLastScrollTime = 0;

    static const int SURFACE_SWITCH_MS = 120; // switch overlay every 120ms
    static const int SCROLL_SPEED_PX   = 1;   // pixels per 16ms tick

    void buildAnimSurface(DrawingSurface* surf, int index, int w, int h);
};
