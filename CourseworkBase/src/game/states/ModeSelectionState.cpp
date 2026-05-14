#include "header.h"
#include "ModeSelectionState.h"
#include "Scykc5Engine.h"

namespace
{
    const int SOURCE_W = 1536;
    const int SOURCE_H = 1024;
}

void ModeSelectionState::onEnter(Scykc5Engine* engine)
{
    m_bgImage.load("resources/menu_mode_selection.png");
    (void)engine;
}

void ModeSelectionState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void ModeSelectionState::drawBackground(Scykc5Engine* engine)
{
    if (m_bgImage.exists())
    {
        m_bgImage.render(
            engine->getBackgroundSurface(),
            0, 0, m_bgImage.getWidth(), m_bgImage.getHeight(),
            0, 0, engine->getWindowWidth(), engine->getWindowHeight());
    }
    else
    {
        engine->fillBackground(0x050708);
        Font* titleFont = engine->getFont("resources/Cornerstone Regular.ttf", 64);
        Font* optionFont = engine->getFont("resources/Cornerstone Regular.ttf", 40);
        engine->drawBackgroundString(360, 120, "GAME MODE SELECT", 0xffcc22, titleFont);
        engine->drawBackgroundString(190, 360, "EASY MODE", 0x8adf3d, optionFont);
        engine->drawBackgroundString(585, 360, "HARD MODE", 0xff5a2b, optionFont);
        engine->drawBackgroundString(935, 360, "EXTREME FOG MODE", 0xb35cff, optionFont);
    }
}

void ModeSelectionState::drawHUD(Scykc5Engine* engine) { (void)engine; }
void ModeSelectionState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }

int ModeSelectionState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void ModeSelectionState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)engine;
    (void)iCurrentTime;
}

bool ModeSelectionState::inScaledRect(
    Scykc5Engine* engine,
    int x,
    int y,
    int left,
    int top,
    int right,
    int bottom) const
{
    int sx = x * SOURCE_W / engine->getWindowWidth();
    int sy = y * SOURCE_H / engine->getWindowHeight();
    return sx >= left && sx <= right && sy >= top && sy <= bottom;
}

void ModeSelectionState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_ESCAPE || iKeyCode == SDLK_BACKSPACE)
        engine->transitionToMenu();
    else if (iKeyCode == SDLK_1)
        engine->transitionToPlaying(GameMode::Easy);
    else if (iKeyCode == SDLK_2 || iKeyCode == SDLK_RETURN)
        engine->transitionToPlaying(GameMode::Hard);
    else if (iKeyCode == SDLK_3)
        engine->transitionToPlaying(GameMode::ExtremeFog);
}

void ModeSelectionState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    if (btn != SDL_BUTTON_LEFT)
        return;

    if (inScaledRect(engine, x, y, 158, 311, 532, 822))
        engine->transitionToPlaying(GameMode::Easy);
    else if (inScaledRect(engine, x, y, 580, 311, 954, 822))
        engine->transitionToPlaying(GameMode::Hard);
    else if (inScaledRect(engine, x, y, 1004, 311, 1378, 822))
        engine->transitionToPlaying(GameMode::ExtremeFog);
    else if (inScaledRect(engine, x, y, 565, 850, 950, 925))
        engine->transitionToMenu();
}
