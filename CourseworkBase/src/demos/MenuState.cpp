#include "header.h"
#include "MenuState.h"
#include "Scykc5Engine.h"

void MenuState::onEnter(Scykc5Engine* engine)   { (void)engine; }
void MenuState::onExit(Scykc5Engine* engine)    { (void)engine; }
void MenuState::drawHUD(Scykc5Engine* engine)   { (void)engine; }
void MenuState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void MenuState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }
void MenuState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

void MenuState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x000033);
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 60, 150,
        "BOMB-IT",
        0xFFFFFF, NULL
    );
    engine->drawBackgroundString(
        engine->getWindowWidth() / 2 - 120, 250,
        "Press ENTER to play, L to load",
        0xAAAAAA, NULL
    );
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
    if (iKeyCode == SDLK_RETURN || iKeyCode == SDLK_l)
        engine->transitionToPlaying();
}
