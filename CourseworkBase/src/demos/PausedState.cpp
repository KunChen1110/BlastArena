#include "header.h"
#include "PausedState.h"
#include "Scykc5Engine.h"

void PausedState::onEnter(Scykc5Engine* engine)    { (void)engine; }
void PausedState::onExit(Scykc5Engine* engine)     { (void)engine; }
void PausedState::drawHUD(Scykc5Engine* engine)    { (void)engine; }
void PausedState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void PausedState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }
void PausedState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

void PausedState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x222222);
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 50, 180,
        "PAUSED",
        0xFFFFFF, NULL
    );
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 150, 260,
        "Press ESC to resume, M for Menu",
        0xAAAAAA, NULL
    );
}

int PausedState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void PausedState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_ESCAPE)
        engine->transitionToResume();
    else if (iKeyCode == SDLK_m)
        engine->transitionToMenu();
}
