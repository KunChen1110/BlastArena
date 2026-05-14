#include "header.h"
#include "MenuState.h"
#include "Scykc5Engine.h"

namespace
{
    int scaledMenuX(Scykc5Engine* engine, int sourceX)
    {
        return sourceX * engine->getWindowWidth() / 1536;
    }

    int scaledMenuY(Scykc5Engine* engine, int sourceY)
    {
        return sourceY * engine->getWindowHeight() / 1024;
    }

    bool inScaledRect(Scykc5Engine* engine, int x, int y, int x1, int y1, int x2, int y2)
    {
        return x >= scaledMenuX(engine, x1) && x <= scaledMenuX(engine, x2)
            && y >= scaledMenuY(engine, y1) && y <= scaledMenuY(engine, y2);
    }
}

MenuState::MenuState()  {}
MenuState::~MenuState() {}

void MenuState::onEnter(Scykc5Engine* engine)
{
    m_skyLayer.load("resources/menu_background.png");
    m_middleLayer.load("resources/menu_midground.png");
    m_topLayer.load("resources/menu_foreground.png");
    if (!m_skyLayer.exists())
        m_skyLayer.load("resources/menu_background_fallback.png");
    m_iSkyOffset = 0;
    m_iLastScrollTime = engine ? engine->getModifiedTime() : 0;
}

void MenuState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void MenuState::drawBackground(Scykc5Engine* engine)
{
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();
    engine->fillBackground(0x1a1a2e);

    if (m_skyLayer.exists())
    {
        int renderedW = m_skyLayer.getWidth() * h / m_skyLayer.getHeight();
        if (renderedW < w)
            renderedW = w;
        int offset = renderedW > 0 ? m_iSkyOffset % renderedW : 0;

        m_skyLayer.render(
            engine->getBackgroundSurface(),
            0, 0, m_skyLayer.getWidth(), m_skyLayer.getHeight(),
            -offset, 0, renderedW, h);
        m_skyLayer.render(
            engine->getBackgroundSurface(),
            0, 0, m_skyLayer.getWidth(), m_skyLayer.getHeight(),
            renderedW - offset, 0, renderedW, h);
    }
    else
    {
        // Fallback if image fails to load
        engine->drawBackgroundString(
            w / 2 - 80, h / 2 - 40,
            "BLAST ARENA", 0xFFDD00, NULL);
        engine->drawBackgroundString(
            w / 2 - 130, h / 2 + 20,
            "Press ENTER to play", 0xCCCCCC, NULL);
    }
}

void MenuState::drawScaledLayer(Scykc5Engine* engine, const AlphaImage& image, DrawingSurface* surface) const
{
    if (!image.exists())
        return;
    image.render(
        surface,
        0, 0, image.getWidth(), image.getHeight(),
        0, 0, engine->getWindowWidth(), engine->getWindowHeight());
}

void MenuState::drawHUD(Scykc5Engine* engine)
{
    drawScaledLayer(engine, m_middleLayer, engine->getForegroundSurface());
    drawScaledLayer(engine, m_topLayer, engine->getForegroundSurface());

    Font* hintFont = engine->getFont("resources/Cornerstone Regular.ttf", 24);
    engine->drawForegroundString(388, 742, "L LOAD SAVE", 0x24190f, hintFont);
    engine->drawForegroundString(384, 738, "L LOAD SAVE", 0xfff0d0, hintFont);
}
void MenuState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }

void MenuState::update(Scykc5Engine* engine, int iCurrentTime)
{
    if (!engine)
        return;
    if (iCurrentTime - m_iLastScrollTime < 30)
        return;
    m_iLastScrollTime = iCurrentTime;
    m_iSkyOffset = (m_iSkyOffset + 1) % 100000;
    engine->lockAndSetupBackground();
    engine->redrawDisplay();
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
        engine->transitionToModeSelection();
    else if (iKeyCode == SDLK_l)
        engine->transitionToPlayingFromSave();
    else if (iKeyCode == SDLK_h)
        engine->transitionToHowToPlay();
}

void MenuState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)btn;
    // Button bounds are from menu_foreground.png source coordinates (1536x1024).
    if (inScaledRect(engine, x, y, 501, 552, 978, 656))
        engine->transitionToModeSelection();
    else if (inScaledRect(engine, x, y, 501, 673, 979, 780))
        engine->transitionToHowToPlay();
    else if (inScaledRect(engine, x, y, 501, 796, 977, 895))
        engine->transitionToHighScores();
}
