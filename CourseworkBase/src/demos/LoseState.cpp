#include "header.h"
#include "LoseState.h"
#include "Scykc5Engine.h"
#include "GameplayLogic.h"
#include <cstdio>

namespace
{
    void drawSmallCrate(Scykc5Engine* engine, int x, int y)
    {
        engine->drawBackgroundRectangle(x, y, x + 56, y + 56, 0x5a2f17);
        engine->drawBackgroundRectangle(x + 5, y + 5, x + 51, y + 51, 0x8a4a20);
        engine->drawBackgroundThickLine(x + 8, y + 8, x + 48, y + 48, 0x2a1208, 4);
        engine->drawBackgroundThickLine(x + 48, y + 8, x + 8, y + 48, 0x2a1208, 4);
    }

    void drawSmallStone(Scykc5Engine* engine, int x, int y)
    {
        engine->drawBackgroundRectangle(x, y, x + 62, y + 62, 0x1c1f1f);
        engine->drawBackgroundRectangle(x + 6, y + 6, x + 56, y + 56, 0x343535);
        engine->drawBackgroundThickLine(x + 12, y + 20, x + 48, y + 12, 0x555656, 3);
        engine->drawBackgroundThickLine(x + 14, y + 45, x + 54, y + 34, 0x111414, 3);
    }

    void drawHudGhost(Scykc5Engine* engine)
    {
        Font* font = engine->getFont("resources/Cornerstone Regular.ttf", 34);
        engine->drawBackgroundString(132, 36, "x 2", 0x8b8279, font);
        engine->drawBackgroundString(625, 32, "01:24", 0x8b8279, font);
        engine->drawBackgroundString(1170, 36, "2 / 3", 0x8b8279, font);
        engine->drawBackgroundOval(55, 26, 95, 66, 0x2f0f0b);
        engine->drawBackgroundOval(300, 22, 342, 64, 0x161b1e);
        engine->drawBackgroundOval(1114, 22, 1155, 62, 0x8d806f);
    }
}

void LoseState::onEnter(Scykc5Engine* engine)
{
    (void)engine;
    m_imgPanel.load("resources/gameover.png");
}

void LoseState::onExit(Scykc5Engine* engine)     { (void)engine; }
void LoseState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void LoseState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

int LoseState::panelX(Scykc5Engine* engine) const
{
    return (engine->getWindowWidth() - panelW()) / 2;
}

int LoseState::panelY() const
{
    return 98;
}

int LoseState::panelW() const
{
    return 760;
}

int LoseState::panelH() const
{
    return 650;
}

bool LoseState::isRetryButton(int x, int y, Scykc5Engine* engine) const
{
    int px = panelX(engine);
    int py = panelY();
    return x >= px + 105 && x <= px + 388 && y >= py + 530 && y <= py + 604;
}

bool LoseState::isMenuButton(int x, int y, Scykc5Engine* engine) const
{
    int px = panelX(engine);
    int py = panelY();
    return x >= px + 425 && x <= px + 710 && y >= py + 530 && y <= py + 604;
}

void LoseState::drawDungeonBackdrop(Scykc5Engine* engine)
{
    engine->fillBackground(0x020706);

    const int tile = 70;
    for (int y = 80; y < engine->getWindowHeight(); y += tile)
    {
        for (int x = 10; x < engine->getWindowWidth(); x += tile)
        {
            unsigned int base = ((x / tile + y / tile) % 2 == 0) ? 0x10180e : 0x151d12;
            engine->drawBackgroundRectangle(x, y, x + tile - 2, y + tile - 2, base);
            engine->drawBackgroundRectangle(x + 5, y + 5, x + tile - 8, y + tile - 8, base + 0x030402);
            engine->drawBackgroundThickLine(x, y, x + tile - 2, y, 0x070b08, 3);
            engine->drawBackgroundThickLine(x, y, x, y + tile - 2, 0x070b08, 3);
        }
    }

    drawSmallCrate(engine, 96, 165);
    drawSmallCrate(engine, 1046, 573);
    drawSmallCrate(engine, 1018, 642);
    drawSmallStone(engine, 125, 600);
    drawSmallStone(engine, 1085, 327);
    drawSmallStone(engine, 1048, 105);
    engine->drawBackgroundOval(86, 635, 138, 687, 0x1b2428);
    engine->drawBackgroundOval(1096, 182, 1144, 230, 0x4b1510);

    engine->drawBackgroundRectangle(0, 0, engine->getWindowWidth() - 1, 86, 0x010607);
    drawHudGhost(engine);

    engine->drawBackgroundRectangle(0, 0, engine->getWindowWidth() - 1, 28, 0x010405);
    engine->drawBackgroundRectangle(0, engine->getWindowHeight() - 54, engine->getWindowWidth() - 1, engine->getWindowHeight() - 1, 0x010405);
    engine->drawBackgroundRectangle(0, 0, 48, engine->getWindowHeight() - 1, 0x010405);
    engine->drawBackgroundRectangle(engine->getWindowWidth() - 49, 0, engine->getWindowWidth() - 1, engine->getWindowHeight() - 1, 0x010405);
}

void LoseState::drawBackground(Scykc5Engine* engine)
{
    drawDungeonBackdrop(engine);

    int px = panelX(engine);
    int py = panelY();
    if (m_imgPanel.exists())
    {
        m_imgPanel.render(
            engine->getBackgroundSurface(),
            330, 116, 880, 770,
            px, py, panelW(), panelH());
    }
    else
    {
        engine->drawBackgroundRectangle(px, py, px + panelW(), py + panelH(), 0x160504);
        engine->drawBackgroundRectangle(px + 12, py + 12, px + panelW() - 12, py + panelH() - 12, 0x080202);
        engine->drawBackgroundString(px + 230, py + 120, "GAME OVER", 0xff4b2a, NULL);
    }

    Font* causeFont = engine->getFont("resources/Cornerstone Regular.ttf", 28);
    Font* valueFont = engine->getFont("resources/Cornerstone Regular.ttf", 34);
    char buf[64];

    const char* cause = (m_summary.cause == LoseCause::Enemy)
        ? "Killed by enemy"
        : "Killed by yourself";
    engine->drawBackgroundString(px + 238, py + 300, cause, 0xe8d7b8, causeFont);

    std::string clock = GameplayLogic::formatClock(m_summary.elapsedSeconds);
    engine->drawBackgroundString(px + 560, py + 382, clock.c_str(), 0xffc122, valueFont);

    snprintf(buf, sizeof(buf), "%d / %d", m_summary.enemiesDefeated, m_summary.totalEnemies);
    engine->drawBackgroundString(px + 575, py + 462, buf, 0xffc122, valueFont);

    snprintf(buf, sizeof(buf), "%d", m_summary.cratesDestroyed);
    engine->drawBackgroundString(px + 618, py + 542, buf, 0xffc122, valueFont);
}

void LoseState::drawHUD(Scykc5Engine* engine)
{
    (void)engine;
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
        engine->transitionToPlaying();
    else if (iKeyCode == SDLK_ESCAPE)
        engine->transitionToMenu();
}

void LoseState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    if (btn != SDL_BUTTON_LEFT)
        return;
    if (isRetryButton(x, y, engine))
        engine->transitionToPlaying();
    else if (isMenuButton(x, y, engine))
        engine->transitionToMenu();
}
