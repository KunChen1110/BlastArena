#include "header.h"
#include "MenuState.h"
#include "Scykc5Engine.h"

MenuState::MenuState()  {}
MenuState::~MenuState() {}

void MenuState::onEnter(Scykc5Engine* engine)
{
    m_bgImage.load("resources/menu_bg.png");
    (void)engine;
}

void MenuState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void MenuState::drawBackground(Scykc5Engine* engine)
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
        // Fallback if image fails to load
        engine->fillBackground(0x1a1a2e);
        engine->drawBackgroundString(
            engine->getWindowWidth() / 2 - 80, engine->getWindowHeight() / 2 - 40,
            "BLAST ARENA", 0xFFDD00, NULL);
        engine->drawBackgroundString(
            engine->getWindowWidth() / 2 - 130, engine->getWindowHeight() / 2 + 20,
            "Press ENTER to play", 0xCCCCCC, NULL);
    }
}

void MenuState::drawHUD(Scykc5Engine* engine)       { (void)engine; }
void MenuState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }

void MenuState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)engine;
    (void)iCurrentTime;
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
        engine->transitionToPlayingFromSave();
    else if (iKeyCode == SDLK_h)
        engine->transitionToHowToPlay();
}

void MenuState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)btn;
    // START button (red): x=460-835, y=495-570
    if (x >= 460 && x <= 835 && y >= 495 && y <= 570)
        engine->transitionToPlaying();
    // HOW TO PLAY button (blue): x=460-835, y=605-680
    else if (x >= 460 && x <= 835 && y >= 605 && y <= 680)
        engine->transitionToHowToPlay();
}
