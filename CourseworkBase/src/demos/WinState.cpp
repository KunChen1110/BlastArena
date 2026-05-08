#include "header.h"
#include "WinState.h"
#include "Scykc5Engine.h"
#include "GameplayLogic.h"
#include "SaveManager.h"
#include <cstdio>

namespace
{
    int scaledX(Scykc5Engine* engine, int sourceX)
    {
        return sourceX * engine->getWindowWidth() / 1536;
    }

    int scaledY(Scykc5Engine* engine, int sourceY)
    {
        return sourceY * engine->getWindowHeight() / 1024;
    }

    int approxTextWidth(const std::string& text, int fontSize)
    {
        return (int)text.size() * fontSize * 3 / 5;
    }
}

WinState::WinState(const WinSummary& summary)
    : m_summary(summary)
    , m_sName("")
{
}

void WinState::onEnter(Scykc5Engine* engine)
{
    (void)engine;
    m_imgPanel.load("resources/victory.png");
}
void WinState::onExit(Scykc5Engine* engine)     { (void)engine; }
void WinState::drawHUD(Scykc5Engine* engine)    { (void)engine; }
void WinState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void WinState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

bool WinState::isMenuButton(int x, int y, Scykc5Engine* engine) const
{
    return x >= scaledX(engine, 170) && x <= scaledX(engine, 575)
        && y >= scaledY(engine, 812) && y <= scaledY(engine, 918);
}

bool WinState::isPlayAgainButton(int x, int y, Scykc5Engine* engine) const
{
    return x >= scaledX(engine, 980) && x <= scaledX(engine, 1340)
        && y >= scaledY(engine, 812) && y <= scaledY(engine, 918);
}

void WinState::redraw(Scykc5Engine* engine)
{
    engine->lockAndSetupBackground();
    engine->redrawDisplay();
}

void WinState::saveScore(Scykc5Engine* engine)
{
    if (m_bSaved)
        return;
    std::string name = m_sName.empty() ? "AAA" : m_sName;
    SaveManager::addHighScore(SaveManager::HIGHSCORE_PATH, name, m_summary.score);
    m_bSaved = true;
    redraw(engine);
}

void WinState::drawBackground(Scykc5Engine* engine)
{
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();
    engine->fillBackground(0x02070b);

    if (m_imgPanel.exists())
    {
        m_imgPanel.render(
            engine->getBackgroundSurface(),
            0, 0, m_imgPanel.getWidth(), m_imgPanel.getHeight(),
            0, 0, w, h);
    }
    else
    {
        engine->fillBackground(0x06131a);
        Font* fallbackTitle = engine->getFont("resources/Cornerstone Regular.ttf", 96);
        engine->drawBackgroundString(w / 2 - 230, 110, "YOU WIN!", 0xffcc22, fallbackTitle);
    }

    Font* valueFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 48));
    Font* nameFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 56));
    Font* savedFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 26));

    char buf[64];
    const int valueRight = scaledX(engine, 1210);
    const int valueFontSize = scaledY(engine, 48);

    std::string clock = GameplayLogic::formatClock(m_summary.elapsedSeconds);
    engine->drawBackgroundString(
        valueRight - approxTextWidth(clock, valueFontSize),
        scaledY(engine, 395),
        clock.c_str(), 0xf4d88f, valueFont);

    snprintf(buf, sizeof(buf), "%d / %d", m_summary.enemiesDefeated, m_summary.totalEnemies);
    std::string enemies = buf;
    engine->drawBackgroundString(
        valueRight - approxTextWidth(enemies, valueFontSize),
        scaledY(engine, 480),
        enemies.c_str(), 0xf4d88f, valueFont);

    snprintf(buf, sizeof(buf), "%d", m_summary.score);
    std::string score = buf;
    engine->drawBackgroundString(
        valueRight - approxTextWidth(score, valueFontSize),
        scaledY(engine, 565),
        score.c_str(), 0xf4d88f, valueFont);

    std::string nameDisplay;
    for (std::size_t i = 0; i < m_sName.size(); ++i)
    {
        if (i > 0) nameDisplay += " ";
        nameDisplay += m_sName[i];
    }
    if (!nameDisplay.empty()) nameDisplay += " ";
    nameDisplay += "_";

    const int nameFontSize = scaledY(engine, 56);
    int nameX = w / 2 - approxTextWidth(nameDisplay, nameFontSize) / 2;
    engine->drawBackgroundString(
        nameX,
        scaledY(engine, 725),
        nameDisplay.c_str(), 0xf7f7f7, nameFont);

    if (m_bSaved)
        engine->drawBackgroundString(
            w / 2 - scaledX(engine, 80),
            scaledY(engine, 785),
            "SAVED", 0x73db45, savedFont);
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
    {
        saveScore(engine);
        return;
    }

    if (iKeyCode == SDLK_m || iKeyCode == SDLK_ESCAPE)
    {
        engine->transitionToMenu();
        return;
    }

    if (m_bSaved)
        return;

    if (iKeyCode == SDLK_BACKSPACE)
    {
        if (!m_sName.empty())
            m_sName.pop_back();
        redraw(engine);
        return;
    }

    if ((int)m_sName.size() < MAX_NAME_LEN)
    {
        if (iKeyCode >= SDLK_a && iKeyCode <= SDLK_z)
        {
            m_sName += (char)('A' + (iKeyCode - SDLK_a));
            redraw(engine);
        }
        else if (iKeyCode >= SDLK_0 && iKeyCode <= SDLK_9)
        {
            m_sName += (char)('0' + (iKeyCode - SDLK_0));
            redraw(engine);
        }
    }
}

void WinState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    if (btn != SDL_BUTTON_LEFT)
        return;

    if (isMenuButton(x, y, engine))
        engine->transitionToMenu();
    else if (isPlayAgainButton(x, y, engine))
        engine->transitionToPlaying();
}
