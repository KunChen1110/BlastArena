#include "header.h"
#include "HowToPlayState.h"
#include "Scykc5Engine.h"

void HowToPlayState::onEnter(Scykc5Engine* engine)
{
    m_bgImage.load("resources/help_background.png");
    (void)engine;
}

void HowToPlayState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void HowToPlayState::drawBackground(Scykc5Engine* engine)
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
        engine->fillBackground(0x1a1a2e);
        engine->drawBackgroundString(
            engine->getWindowWidth() / 2 - 80, engine->getWindowHeight() / 2,
            "HOW TO PLAY", 0xFFFFFF, NULL);
    }
}

void HowToPlayState::drawHUD(Scykc5Engine* engine) { (void)engine; }
void HowToPlayState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }

void HowToPlayState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)engine;
    (void)iCurrentTime;
}

int HowToPlayState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void HowToPlayState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    // Any key returns to menu
    if (iKeyCode == SDLK_ESCAPE || iKeyCode == SDLK_RETURN || iKeyCode == SDLK_BACKSPACE)
        engine->transitionToMenu();
}

void HowToPlayState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)btn;
    // HOME button at bottom centre: approx x=560-740, y=735-785
    if (x >= 520 && x <= 780 && y >= 720 && y <= 800)
        engine->transitionToMenu();
}
