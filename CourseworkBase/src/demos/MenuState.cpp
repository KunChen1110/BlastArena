#include "header.h"
#include "MenuState.h"
#include "Scykc5Engine.h"

// Pulsing border colors for each of the 4 animated overlay surfaces
static const unsigned int BORDER_COLORS[MENU_ANIM_SURFACES] = {
    0xFF4400, 0xFF8800, 0xFFCC00, 0xFF8800
};

MenuState::MenuState()
{
    for (int i = 0; i < MENU_ANIM_SURFACES; i++)
        m_pAnimSurfaces[i] = nullptr;
}

MenuState::~MenuState()
{
    for (int i = 0; i < MENU_ANIM_SURFACES; i++)
    {
        delete m_pAnimSurfaces[i];
        m_pAnimSurfaces[i] = nullptr;
    }
}

// Build one overlay surface: a thick colored border at different brightness
void MenuState::buildAnimSurface(DrawingSurface* surf, int index, int w, int h)
{
    unsigned int col = BORDER_COLORS[index];
    surf->fillSurface(0x00000000);  // transparent/black base

    // Draw thick border as nested rectangles
    int thickness = 8 + index * 3;
    for (int t = 0; t < thickness; t++)
    {
        surf->drawRectangle(t, t, w - 1 - t, h - 1 - t, col);
    }
}

void MenuState::onEnter(Scykc5Engine* engine)
{
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();

    // Create MENU_ANIM_SURFACES DrawingSurface objects for animated border
    for (int i = 0; i < MENU_ANIM_SURFACES; i++)
    {
        m_pAnimSurfaces[i] = new DrawingSurface(engine);
        m_pAnimSurfaces[i]->createSurface(w, h);
        buildAnimSurface(m_pAnimSurfaces[i], i, w, h);
    }

    m_iCurrentSurface  = 0;
    m_iScrollOffset    = 0;
    m_iLastSurfaceSwitch = 0;
    m_iLastScrollTime    = 0;

    engine->setScrollBackground(true);
    engine->setScrollOffset(0);
}

void MenuState::onExit(Scykc5Engine* engine)
{
    engine->setScrollBackground(false);
    engine->setScrollOffset(0);

    for (int i = 0; i < MENU_ANIM_SURFACES; i++)
    {
        delete m_pAnimSurfaces[i];
        m_pAnimSurfaces[i] = nullptr;
    }
}

void MenuState::drawBackground(Scykc5Engine* engine)
{
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();

    // Dark starfield scrollable background
    engine->fillBackground(0x000020);

    // Draw star pattern (static, scrolling is handled by copyAllBackgroundBuffer)
    // Use a deterministic pseudo-random pattern so stars look consistent
    unsigned int seed = 12345;
    for (int i = 0; i < 200; i++)
    {
        seed = seed * 1664525u + 1013904223u;
        int sx = (int)(seed % (unsigned int)w);
        seed = seed * 1664525u + 1013904223u;
        int sy = (int)(seed % (unsigned int)h);
        seed = seed * 1664525u + 1013904223u;
        unsigned int brightness = 120 + (seed % 136);
        unsigned int col = (brightness << 16) | (brightness << 8) | brightness;
        engine->drawBackgroundOval(sx - 1, sy - 1, sx + 1, sy + 1, col);
    }

    // Title text
    engine->drawBackgroundString(
        w / 2 - 60, h / 2 - 80,
        "BOMB-IT",
        0xFFDD00, NULL
    );
    engine->drawBackgroundString(
        w / 2 - 130, h / 2,
        "Press ENTER to play",
        0xCCCCCC, NULL
    );
    engine->drawBackgroundString(
        w / 2 - 130, h / 2 + 40,
        "Press L to load save",
        0xAAAAAA, NULL
    );
}

void MenuState::drawHUD(Scykc5Engine* engine)   { (void)engine; }
void MenuState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void MenuState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }

void MenuState::update(Scykc5Engine* engine, int iCurrentTime)
{
    bool redraw = false;

    // Scroll background: advance offset each tick
    if (iCurrentTime - m_iLastScrollTime >= 16)
    {
        m_iScrollOffset += SCROLL_SPEED_PX;
        engine->setScrollOffset(m_iScrollOffset);
        m_iLastScrollTime = iCurrentTime;
        redraw = true;
    }

    // Cycle animated border surfaces
    if (iCurrentTime - m_iLastSurfaceSwitch >= SURFACE_SWITCH_MS)
    {
        m_iCurrentSurface = (m_iCurrentSurface + 1) % MENU_ANIM_SURFACES;
        m_iLastSurfaceSwitch = iCurrentTime;
        redraw = true;
    }

    if (redraw)
    {
        // Draw the animated border directly onto the foreground (on top of scrolled BG)
        int w = engine->getWindowWidth();
        int h = engine->getWindowHeight();
        unsigned int col = BORDER_COLORS[m_iCurrentSurface];
        int thickness = 8 + m_iCurrentSurface * 3;
        engine->lockForegroundForDrawing();
        for (int t = 0; t < thickness; t++)
            engine->getForegroundSurface()->drawRectangle(t, t, w - 1 - t, h - 1 - t, col);
        engine->unlockForegroundForDrawing();
    }
}

int MenuState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void MenuState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_RETURN)
        engine->transitionToPlaying();
    else if (iKeyCode == SDLK_l)
        engine->transitionToPlaying();  // Phase 8: will load saved state
}
