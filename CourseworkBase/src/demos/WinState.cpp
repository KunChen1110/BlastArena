#include "header.h"
#include "WinState.h"
#include "Scykc5Engine.h"

void WinState::onEnter(Scykc5Engine* engine)    { (void)engine; }
void WinState::onExit(Scykc5Engine* engine)     { (void)engine; }
void WinState::drawHUD(Scykc5Engine* engine)    { (void)engine; }
void WinState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void WinState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }
void WinState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

void WinState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x003300);
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 60, 150,
        "YOU WIN!",
        0xFFFFFF, NULL
    );
    char buf[64];
    snprintf(buf, sizeof(buf), "Score: %d", m_iScore);
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 60, 220,
        buf,
        0xFFFFFF, NULL
    );
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 110, 290,
        "Press ENTER to enter your name",
        0xAAAAAA, NULL
    );
}

int WinState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void WinState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_RETURN)
        engine->transitionToNameEntry(m_iScore);  // enter name before going to menu
}
