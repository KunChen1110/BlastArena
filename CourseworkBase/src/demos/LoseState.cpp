#include "header.h"
#include "LoseState.h"
#include "Scykc5Engine.h"

void LoseState::onEnter(Scykc5Engine* engine)    { (void)engine; }
void LoseState::onExit(Scykc5Engine* engine)     { (void)engine; }
void LoseState::drawHUD(Scykc5Engine* engine)    { (void)engine; }
void LoseState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void LoseState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }
void LoseState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

void LoseState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x330000);
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 70, 150,
        "GAME OVER",
        0xFF4444, NULL
    );
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 100, 250,
        "Press ENTER to return to menu",
        0xAAAAAA, NULL
    );
}

int LoseState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void LoseState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_RETURN)
        engine->transitionToMenu();
}
