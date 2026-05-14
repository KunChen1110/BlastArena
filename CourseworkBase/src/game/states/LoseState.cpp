#include "header.h"
#include "LoseState.h"
#include "Scykc5Engine.h"
#include "GameplayLogic.h"
#include <cstdio>

namespace
{
    void darkenForeground(Scykc5Engine* engine, int percent)
    {
        DrawingSurface* surface = engine->getForegroundSurface();
        int w = surface->getSurfaceWidth();
        int h = surface->getSurfaceHeight();
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                unsigned int c = surface->rawGetPixel(x, y);
                int r = ((c >> 16) & 0xff) * percent / 100;
                int g = ((c >> 8) & 0xff) * percent / 100;
                int b = (c & 0xff) * percent / 100;
                surface->rawSetPixel(x, y, (unsigned int)((r << 16) | (g << 8) | b));
            }
        }
    }
}

LoseState::LoseState(const LoseSummary& summary, std::unique_ptr<GameState> suspended)
    : m_summary(summary)
    , m_pSuspendedState(std::move(suspended))
{
}

void LoseState::onEnter(Scykc5Engine* engine)
{
    (void)engine;
    m_imgPanel.load("resources/lose_gameover.png");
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

void LoseState::drawBackground(Scykc5Engine* engine)
{
    if (m_pSuspendedState)
        m_pSuspendedState->drawBackground(engine);
    else
        engine->fillBackground(0x020706);
}

void LoseState::drawHUD(Scykc5Engine* engine)
{
    if (m_pSuspendedState)
        m_pSuspendedState->drawHUD(engine);

    darkenForeground(engine, 42);
    int px = panelX(engine);
    int py = panelY();
    if (m_imgPanel.exists())
    {
        m_imgPanel.render(
            engine->getForegroundSurface(),
            330, 116, 880, 770,
            px, py, panelW(), panelH());
    }
    else
    {
        engine->drawForegroundRectangle(px, py, px + panelW(), py + panelH(), 0x160504);
        engine->drawForegroundRectangle(px + 12, py + 12, px + panelW() - 12, py + panelH() - 12, 0x080202);
        engine->drawForegroundString(px + 230, py + 120, "GAME OVER", 0xff4b2a, NULL);
    }

    Font* causeFont = engine->getFont("resources/Cornerstone Regular.ttf", 28);
    Font* valueFont = engine->getFont("resources/Cornerstone Regular.ttf", 34);
    char buf[64];

    const char* cause = (m_summary.cause == LoseCause::Enemy)
        ? "Killed by enemy"
        : "Killed by yourself";
    engine->drawForegroundString(px + 250, py + 260, cause, 0xe8d7b8, causeFont);

    std::string clock = GameplayLogic::formatClock(m_summary.elapsedSeconds);
    engine->drawForegroundString(px + 565, py + 315, clock.c_str(), 0xffc122, valueFont);

    snprintf(buf, sizeof(buf), "%d / %d", m_summary.enemiesDefeated, m_summary.totalEnemies);
    engine->drawForegroundString(px + 582, py + 386, buf, 0xffc122, valueFont);

    snprintf(buf, sizeof(buf), "%d", m_summary.cratesDestroyed);
    engine->drawForegroundString(px + 630, py + 451, buf, 0xffc122, valueFont);
}

int LoseState::setupObjects(Scykc5Engine* engine)
{
    (void)engine;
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
