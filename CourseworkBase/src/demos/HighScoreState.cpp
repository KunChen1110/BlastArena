#include "header.h"
#include "HighScoreState.h"
#include "HighScoreLayout.h"
#include "Scykc5Engine.h"
#include <algorithm>
#include <cstdio>

namespace
{
    const int SCENE_W = 1599;
    const int SCENE_H = 984;

    int textWidthApprox(const char* text, int fontSize)
    {
        int len = 0;
        while (text[len] != '\0') ++len;
        return len * fontSize * 3 / 5;
    }

}

HighScoreState::HighScoreState()
    : m_scrollX(0)
    , m_scrollY(0)
    , m_zoomPercent(100)
    , m_minZoomPercent(82)
    , m_windowW(1300)
    , m_windowH(800)
{
}

void HighScoreState::onEnter(Scykc5Engine* engine)
{
    m_background.load("resources/score.png");
    if (!m_background.exists())
        m_background.load("resources/highscore.png");
    m_instruction.load("resources/instruction.png");
    m_minimap.load("resources/minimap.png");
    m_scores = SaveManager::loadHighScores(SaveManager::HIGHSCORE_PATH);

    m_windowW = engine->getWindowWidth();
    m_windowH = engine->getWindowHeight();
    m_minZoomPercent = HighScoreLayout::coverZoomPercent(m_windowW, m_windowH, SCENE_W, SCENE_H);
    m_zoomPercent = m_minZoomPercent;
    if (m_zoomPercent > 100) m_zoomPercent = 100;
    m_scrollX = 0;
    m_scrollY = 0;
    clampView();
    m_filter.setViewPercent(m_scrollX, m_scrollY, m_zoomPercent);
}

void HighScoreState::onExit(Scykc5Engine* engine)
{
    engine->getForegroundSurface()->setDrawPointsFilter(engine);
}

void HighScoreState::drawBackground(Scykc5Engine* engine)
{
    engine->fillBackground(0x07080b);
}

void HighScoreState::drawHUD(Scykc5Engine* engine)
{
    drawFixedOverlays(engine);
}

void HighScoreState::drawUnderneath(Scykc5Engine* engine)
{
    DrawingSurface* surface = engine->getForegroundSurface();
    FilterPoints* oldFilter = surface->getDrawPointsFilter();
    m_filter.setViewPercent(m_scrollX, m_scrollY, m_zoomPercent);
    surface->setDrawPointsFilter(&m_filter);

    if (m_background.exists())
    {
        m_background.renderFiltered(
            surface,
            0, 0, m_background.getWidth(), m_background.getHeight(),
            0, 0, SCENE_W, SCENE_H);
    }
    else
    {
        engine->drawForegroundRectangle(0, 0, SCENE_W, SCENE_H, 0x141922);
    }

    drawScoresOnPlaque(engine);
    surface->setDrawPointsFilter(oldFilter);
}

void HighScoreState::drawScoresOnPlaque(Scykc5Engine* engine)
{
    Font* rowFont = engine->getFont("resources/Cornerstone Regular.ttf", 22);
    const int playerCenterX = 790;
    const int scoreRightX = 925;
    const int rowY = 356;
    const int rowStep = 34;

    int count = std::min(10, (int)m_scores.size());
    for (int i = 0; i < count; ++i)
    {
        int y = rowY + i * rowStep;
        char score[24];
        snprintf(score, sizeof(score), "%d", m_scores[i].score);

        unsigned int colour = (i == 0) ? 0xffdf76 : 0xf2be58;
        int nameX = playerCenterX - textWidthApprox(m_scores[i].name.c_str(), 22) / 2;
        engine->drawForegroundString(nameX, y, m_scores[i].name.c_str(), colour, rowFont);

        int scoreX = scoreRightX - textWidthApprox(score, 22);
        engine->drawForegroundString(scoreX, y, score, colour, rowFont);
    }
}

void HighScoreState::drawFixedOverlays(Scykc5Engine* engine)
{
    DrawingSurface* surface = engine->getForegroundSurface();
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();

    int miniW = 205;
    int miniH = 141;
    int miniX = w - miniW - 28;
    int miniY = 22;
    if (m_minimap.exists())
    {
        m_minimap.render(
            surface,
            48, 56, 1418, 886,
            miniX, miniY, miniW, miniH);
    }
    else if (m_background.exists())
    {
        m_background.render(
            surface,
            1260, 18, 322, 208,
            miniX, miniY, miniW, miniH);
    }
    else
    {
        engine->drawForegroundRectangle(miniX, miniY, miniX + miniW, miniY + miniH, 0x111820);
    }

    int innerX = miniX + 18;
    int innerY = miniY + 18;
    int innerW = miniW - 36;
    int innerH = miniH - 38;
    HighScoreViewportRect rect = HighScoreLayout::viewportRectForMiniMap(
        m_scrollX, m_scrollY, m_zoomPercent,
        w, h, SCENE_W, SCENE_H,
        innerX, innerY, innerW, innerH);
    engine->drawForegroundThickLine(rect.x, rect.y, rect.x + rect.w, rect.y, 0xffffff, 3);
    engine->drawForegroundThickLine(rect.x, rect.y + rect.h, rect.x + rect.w, rect.y + rect.h, 0xffffff, 3);
    engine->drawForegroundThickLine(rect.x, rect.y, rect.x, rect.y + rect.h, 0xffffff, 3);
    engine->drawForegroundThickLine(rect.x + rect.w, rect.y, rect.x + rect.w, rect.y + rect.h, 0xffffff, 3);

    if (m_instruction.exists())
    {
        const int srcX = 38;
        const int srcY = 326;
        const int srcW = 1794;
        const int srcH = 168;
        int barW = std::min(w - 120, 850);
        int barH = barW * srcH / srcW;
        if (barH > 84)
        {
            barH = 84;
            barW = barH * srcW / srcH;
        }
        int barX = (w - barW) / 2;
        int barY = h - barH - 8;
        m_instruction.render(
            surface,
            srcX, srcY, srcW, srcH,
            barX, barY, barW, barH);
    }
}

int HighScoreState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void HighScoreState::clampView()
{
    if (m_zoomPercent < m_minZoomPercent) m_zoomPercent = m_minZoomPercent;
    if (m_zoomPercent > 170) m_zoomPercent = 170;

    int visibleW = m_windowW * 100 / m_zoomPercent;
    int visibleH = m_windowH * 100 / m_zoomPercent;
    int maxX = std::max(0, SCENE_W - visibleW);
    int maxY = std::max(0, SCENE_H - visibleH);
    m_scrollX = HighScoreLayout::clampInt(m_scrollX, 0, maxX);
    m_scrollY = HighScoreLayout::clampInt(m_scrollY, 0, maxY);
}

void HighScoreState::redraw(Scykc5Engine* engine)
{
    clampView();
    engine->redrawDisplay();
}

void HighScoreState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    const int step = 44;
    if (iKeyCode == SDLK_m || iKeyCode == SDLK_ESCAPE)
    {
        engine->transitionToMenu();
        return;
    }
    if (iKeyCode == SDLK_LEFT || iKeyCode == SDLK_a) m_scrollX -= step;
    else if (iKeyCode == SDLK_RIGHT || iKeyCode == SDLK_d) m_scrollX += step;
    else if (iKeyCode == SDLK_UP || iKeyCode == SDLK_w) m_scrollY -= step;
    else if (iKeyCode == SDLK_DOWN || iKeyCode == SDLK_s) m_scrollY += step;
    else if (iKeyCode == SDLK_q) m_zoomPercent += 10;
    else if (iKeyCode == SDLK_e) m_zoomPercent -= 10;
    else return;
    redraw(engine);
}

void HighScoreState::onMouseWheel(Scykc5Engine* engine, int wheelY)
{
    if (wheelY > 0) m_zoomPercent += 10;
    else if (wheelY < 0) m_zoomPercent -= 10;
    else return;
    redraw(engine);
}

void HighScoreState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    if (btn == SDL_BUTTON_LEFT && x >= 0 && x <= 145 && y >= 0 && y <= 75)
        engine->transitionToMenu();
    else if (btn == SDL_BUTTON_RIGHT)
        engine->transitionToMenu();
}

void HighScoreState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)engine;
    (void)iCurrentTime;
}
