#include "header.h"
#include "PausedState.h"
#include "Scykc5Engine.h"

namespace
{
    const int PAUSE_PANEL_X = 200;
    const int PAUSE_PANEL_Y = 120;
    const int PAUSE_PANEL_W = 900;
    const int PAUSE_PANEL_H = 600;
    const int RESUME_X1 = 457;
    const int RESUME_Y1 = 406;
    const int RESUME_X2 = 843;
    const int RESUME_Y2 = 489;
    const int MENU_X1 = 457;
    const int MENU_Y1 = 515;
    const int MENU_X2 = 843;
    const int MENU_Y2 = 599;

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

    void drawPixelPanel(Scykc5Engine* engine,
                        int x1, int y1, int x2, int y2,
                        unsigned int fill,
                        unsigned int top,
                        unsigned int side,
                        unsigned int dark)
    {
        engine->drawForegroundRectangle(x1 + 14, y1, x2 - 14, y2, fill);
        engine->drawForegroundRectangle(x1, y1 + 14, x2, y2 - 14, fill);
        engine->drawForegroundPolygon(
            x1 + 14, y1, x2 - 14, y1,
            x2, y1 + 14, x2, y2 - 14,
            x2 - 14, y2, x1 + 14, y2,
            x1, y2 - 14, x1, y1 + 14,
            fill);

        engine->drawForegroundThickLine(x1 + 18, y1 + 6, x2 - 18, y1 + 6, top, 5);
        engine->drawForegroundThickLine(x1 + 8, y1 + 18, x1 + 8, y2 - 18, side, 5);
        engine->drawForegroundThickLine(x1 + 18, y2 - 6, x2 - 18, y2 - 6, dark, 5);
        engine->drawForegroundThickLine(x2 - 8, y1 + 18, x2 - 8, y2 - 18, dark, 5);
        engine->drawForegroundThickLine(x1 + 16, y1 + 2, x2 - 16, y1 + 2, 0xffd27a, 2);
        engine->drawForegroundThickLine(x1 + 16, y2 - 2, x2 - 16, y2 - 2, 0x1b1f27, 2);
    }

    void drawDiamond(Scykc5Engine* engine, int cx, int cy, unsigned int colour)
    {
        engine->drawForegroundPolygon(
            cx, cy - 12, cx + 12, cy,
            cx, cy + 12, cx - 12, cy,
            colour);
        engine->drawForegroundPolygon(
            cx, cy - 7, cx + 7, cy,
            cx, cy + 7, cx - 7, cy,
            0xfff2b0);
    }

    void drawPlayIcon(Scykc5Engine* engine, int x, int y)
    {
        engine->drawForegroundTriangle(x, y, x, y + 42, x + 34, y + 21, 0x36190a);
        engine->drawForegroundTriangle(x + 4, y + 3, x + 4, y + 39, x + 31, y + 21, 0xffcc57);
    }

    void drawHomeIcon(Scykc5Engine* engine, int x, int y)
    {
        engine->drawForegroundTriangle(x, y + 24, x + 28, y, x + 56, y + 24, 0xf4efe4);
        engine->drawForegroundRectangle(x + 9, y + 22, x + 47, y + 54, 0xf4efe4);
        engine->drawForegroundRectangle(x + 24, y + 35, x + 34, y + 54, 0x607083);
    }

    void drawCentredText(Scykc5Engine* engine, int y, const char* text, int fontSize, unsigned int colour)
    {
        Font* font = engine->getFont("resources/Cornerstone Regular.ttf", fontSize);
        int x = engine->getWindowWidth() / 2 - (int)strlen(text) * fontSize / 4;
        engine->drawForegroundString(x + 4, y + 5, text, 0x25180f, font);
        engine->drawForegroundString(x, y, text, colour, font);
    }
}

PausedState::PausedState(std::unique_ptr<GameState> suspended)
    : m_pSuspendedState(std::move(suspended))
{
}

std::unique_ptr<GameState> PausedState::releaseSuspendedState()
{
    return std::move(m_pSuspendedState);
}

std::unique_ptr<GameState> PausedState::releaseSuspendedStateForResume()
{
    return releaseSuspendedState();
}

void PausedState::onEnter(Scykc5Engine* engine)
{
    (void)engine;
    m_imgPausePanel.load("resources/pause_panel.png");
}

void PausedState::onExit(Scykc5Engine* engine)
{
    (void)engine;
}

void PausedState::drawHUD(Scykc5Engine* engine)
{
    if (m_pSuspendedState)
        m_pSuspendedState->drawHUD(engine);

    darkenForeground(engine, 36);

    if (m_imgPausePanel.exists())
    {
        m_imgPausePanel.render(
            engine->getForegroundSurface(),
            0, 0, m_imgPausePanel.getWidth(), m_imgPausePanel.getHeight(),
            PAUSE_PANEL_X, PAUSE_PANEL_Y, PAUSE_PANEL_W, PAUSE_PANEL_H);
        return;
    }

    Font* titleFont = engine->getFont("resources/Cornerstone Regular.ttf", 104);
    engine->drawForegroundString(392, 210, "PAUSED", 0x20170f, titleFont);
    engine->drawForegroundString(386, 204, "PAUSED", 0xfff4df, titleFont);

    engine->drawForegroundThickLine(385, 330, 615, 330, 0xd8c7a8, 4);
    engine->drawForegroundThickLine(685, 330, 915, 330, 0xd8c7a8, 4);
    drawDiamond(engine, 650, 330, 0xd8c7a8);

    Font* hintFont = engine->getFont("resources/Cornerstone Regular.ttf", 32);
    engine->drawForegroundString(370, 372, "PRESS", 0xffefd3, hintFont);
    engine->drawForegroundString(485, 372, "ESC", 0xffb000, hintFont);
    engine->drawForegroundString(570, 372, "TO RESUME,", 0xffefd3, hintFont);
    engine->drawForegroundString(760, 372, "M", 0xffb000, hintFont);
    engine->drawForegroundString(805, 372, "FOR MENU", 0xffefd3, hintFont);

    drawPixelPanel(engine, RESUME_X1, RESUME_Y1, RESUME_X2, RESUME_Y2,
                   0xd84317, 0xffb34a, 0xff751e, 0x85220b);
    drawDiamond(engine, RESUME_X1 + 44, (RESUME_Y1 + RESUME_Y2) / 2, 0xffa51c);
    drawDiamond(engine, RESUME_X2 - 44, (RESUME_Y1 + RESUME_Y2) / 2, 0xffa51c);
    drawPlayIcon(engine, RESUME_X1 + 92, RESUME_Y1 + 19);
    drawCentredText(engine, RESUME_Y1 + 22, "RESUME", 42, 0xfff4e8);

    drawPixelPanel(engine, MENU_X1, MENU_Y1, MENU_X2, MENU_Y2,
                   0x5f7080, 0xbfd4e5, 0x8da2b2, 0x2c3844);
    drawDiamond(engine, MENU_X1 + 44, (MENU_Y1 + MENU_Y2) / 2, 0xbac8d2);
    drawDiamond(engine, MENU_X2 - 44, (MENU_Y1 + MENU_Y2) / 2, 0xbac8d2);
    drawHomeIcon(engine, MENU_X1 + 74, MENU_Y1 + 18);
    drawCentredText(engine, MENU_Y1 + 22, "MAIN MENU", 40, 0xfff4e8);
}

void PausedState::drawUnderneath(Scykc5Engine* engine)
{
    (void)engine;
}

void PausedState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{
    (void)btn;
    if (x >= RESUME_X1 && x <= RESUME_X2 && y >= RESUME_Y1 && y <= RESUME_Y2)
        engine->transitionToResume();
    else if (x >= MENU_X1 && x <= MENU_X2 && y >= MENU_Y1 && y <= MENU_Y2)
        engine->transitionToMenu();
}

void PausedState::update(Scykc5Engine* engine, int iCurrentTime)
{
    (void)engine;
    (void)iCurrentTime;
}

void PausedState::drawBackground(Scykc5Engine* engine)
{
    if (m_pSuspendedState)
        m_pSuspendedState->drawBackground(engine);
    else
        engine->fillBackground(0x07100e);
}

int PausedState::setupObjects(Scykc5Engine* engine)
{
    (void)engine;
    return 0;
}

void PausedState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_ESCAPE)
        engine->transitionToResume();
    else if (iKeyCode == SDLK_m)
        engine->transitionToMenu();
}
