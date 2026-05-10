#include "header.h"
#include "WinState.h"
#include "Scykc5Engine.h"
#include "GameplayLogic.h"
#include "SaveManager.h"
#include <algorithm>
#include <cstdio>
#include <vector>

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

    bool isNearWhite(DrawingSurface* surface, int x, int y)
    {
        unsigned int c = surface->rawGetPixel(x, y);
        int r = (c >> 16) & 0xff;
        int g = (c >> 8) & 0xff;
        int b = c & 0xff;
        return r > 245 && g > 245 && b > 245;
    }

    void replaceConnectedWhiteBackgroundWithBlack(DrawingSurface* surface)
    {
        if (surface == NULL)
            return;

        int w = surface->getSurfaceWidth();
        int h = surface->getSurfaceHeight();
        std::vector<unsigned char> seen((std::size_t)w * (std::size_t)h, 0);
        std::vector<int> stack;

        for (int x = 0; x < w; ++x)
        {
            if (isNearWhite(surface, x, 0)) stack.push_back(x);
            if (isNearWhite(surface, x, h - 1)) stack.push_back((h - 1) * w + x);
        }
        for (int y = 0; y < h; ++y)
        {
            if (isNearWhite(surface, 0, y)) stack.push_back(y * w);
            if (isNearWhite(surface, w - 1, y)) stack.push_back(y * w + (w - 1));
        }

        while (!stack.empty())
        {
            int idx = stack.back();
            stack.pop_back();
            if (idx < 0 || idx >= w * h || seen[(std::size_t)idx])
                continue;

            int x = idx % w;
            int y = idx / w;
            if (!isNearWhite(surface, x, y))
                continue;

            seen[(std::size_t)idx] = 1;
            surface->rawSetPixel(x, y, 0x000000);

            if (x > 0) stack.push_back(idx - 1);
            if (x + 1 < w) stack.push_back(idx + 1);
            if (y > 0) stack.push_back(idx - w);
            if (y + 1 < h) stack.push_back(idx + w);
        }

        for (int y = 1; y < h - 1; ++y)
        {
            for (int x = 1; x < w - 1; ++x)
            {
                int idx = y * w + x;
                if (!seen[(std::size_t)idx] && isNearWhite(surface, x, y))
                {
                    if (seen[(std::size_t)(idx - 1)]
                        || seen[(std::size_t)(idx + 1)]
                        || seen[(std::size_t)(idx - w)]
                        || seen[(std::size_t)(idx + w)])
                    {
                        seen[(std::size_t)idx] = 1;
                    }
                }
                if (seen[(std::size_t)idx])
                    surface->rawSetPixel(x, y, 0x000000);
            }
        }
    }

    void drawCenteredForegroundText(
        Scykc5Engine* engine,
        const std::string& text,
        int sourceCenterX,
        int sourceY,
        int fontSize,
        unsigned int colour,
        Font* font)
    {
        int scaledFontSize = scaledY(engine, fontSize);
        int x = scaledX(engine, sourceCenterX) - approxTextWidth(text, scaledFontSize) / 2;
        engine->drawForegroundString(x, scaledY(engine, sourceY), text.c_str(), colour, font);
    }

    void renderFireworkRegion(
        Scykc5Engine* engine,
        const AlphaImage& frame,
        int dstX,
        int dstY,
        int dstW,
        int dstH,
        int opacity)
    {
        int screenW = engine->getWindowWidth();
        int screenH = engine->getWindowHeight();
        if (dstW <= 0 || dstH <= 0 || screenW <= 0 || screenH <= 0)
            return;

        int srcX = dstX * frame.getWidth() / screenW;
        int srcY = dstY * frame.getHeight() / screenH;
        int srcW = std::max(1, dstW * frame.getWidth() / screenW);
        int srcH = std::max(1, dstH * frame.getHeight() / screenH);

        frame.render(
            engine->getBackgroundSurface(),
            srcX, srcY, srcW, srcH,
            dstX, dstY, dstW, dstH,
            opacity);
    }

    void drawFireworkOverlay(Scykc5Engine* engine, const std::vector<AlphaImage>& frames, int frameIndex)
    {
        if (frames.empty())
            return;

        const AlphaImage& frame = frames[(std::size_t)frameIndex % frames.size()];
        int w = engine->getWindowWidth();
        int h = engine->getWindowHeight();
        int sideW = std::max(120, scaledX(engine, 190));
        int topH = std::max(70, scaledY(engine, 125));

        renderFireworkRegion(engine, frame, 0, 0, sideW, h, 90);
        renderFireworkRegion(engine, frame, w - sideW, 0, sideW, h, 90);
        renderFireworkRegion(engine, frame, sideW, 0, w - sideW * 2, topH, 55);
    }
}

WinState::WinState(const WinSummary& summary)
    : m_summary(summary)
    , m_sName("")
{
}

void WinState::onEnter(Scykc5Engine* engine)
{
    m_imgPanel.load("resources/win_victory_panel.png");
    m_fireworkFrames.clear();
    for (int i = 1; i <= 5; ++i)
    {
        char path[64];
        snprintf(path, sizeof(path), "resources/win_firework_%d.png", i);
        AlphaImage frame;
        frame.load(path);
        if (frame.exists())
            m_fireworkFrames.push_back(frame);
    }
    m_iFireworkFrame = 0;
    m_iLastFireworkFrameTime = engine ? engine->getModifiedTime() : 0;
    rebuildAnimatedBackgrounds(engine);
    if (engine)
        engine->switchAnimatedBackgroundSurface(m_iFireworkFrame);
}
void WinState::onExit(Scykc5Engine* engine)
{
    if (engine)
        engine->resetPrimaryBackgroundSurface();
}
void WinState::drawHUD(Scykc5Engine* engine)
{
    drawScoreOverlay(engine);
}
void WinState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void WinState::update(Scykc5Engine* engine, int iCurrentTime)
{
    if (m_fireworkFrames.size() < 2)
        return;
    if (iCurrentTime - m_iLastFireworkFrameTime < 140)
        return;
    m_iLastFireworkFrameTime = iCurrentTime;
    m_iFireworkFrame = (m_iFireworkFrame + 1) % (int)m_fireworkFrames.size();
    engine->switchAnimatedBackgroundSurface(m_iFireworkFrame);
    engine->redrawDisplay();
}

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
    engine->redrawDisplay();
}

void WinState::rebuildAnimatedBackgrounds(Scykc5Engine* engine)
{
    if (!engine)
        return;

    int oldFrame = m_iFireworkFrame;
    for (int i = 0; i < 5; ++i)
    {
        DrawingSurface* surface = engine->getAnimatedBackgroundSurface(i);
        if (!surface)
            continue;
        engine->switchAnimatedBackgroundSurface(i);
        m_iFireworkFrame = m_fireworkFrames.empty() ? 0 : i % (int)m_fireworkFrames.size();
        surface->mySDLLockSurface();
        drawBackground(engine);
        surface->mySDLUnlockSurface();
    }
    m_iFireworkFrame = oldFrame;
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

    if (!m_fireworkFrames.empty())
    {
        const AlphaImage& frame = m_fireworkFrames[(std::size_t)m_iFireworkFrame];
        frame.render(
            engine->getBackgroundSurface(),
            0, 0, frame.getWidth(), frame.getHeight(),
            0, 0, w, h);
    }

    if (m_imgPanel.exists())
    {
        m_imgPanel.render(
            engine->getBackgroundSurface(),
            0, 0, m_imgPanel.getWidth(), m_imgPanel.getHeight(),
            0, 0, w, h);
        replaceConnectedWhiteBackgroundWithBlack(engine->getBackgroundSurface());
    }
    else
    {
        engine->fillBackground(0x06131a);
        Font* fallbackTitle = engine->getFont("resources/Cornerstone Regular.ttf", 96);
        engine->drawBackgroundString(w / 2 - 230, 110, "YOU WIN!", 0xffcc22, fallbackTitle);
    }

    drawFireworkOverlay(engine, m_fireworkFrames, m_iFireworkFrame);

}

void WinState::drawScoreOverlay(Scykc5Engine* engine)
{
    if (!engine)
        return;

    int w = engine->getWindowWidth();
    Font* valueFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 48));
    Font* nameFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 56));
    Font* savedFont = engine->getFont("resources/Cornerstone Regular.ttf", scaledY(engine, 26));

    char buf[64];
    const int valueCenterX = 1018;
    const int valueFontSize = 48;

    std::string clock = GameplayLogic::formatClock(m_summary.elapsedSeconds);
    drawCenteredForegroundText(engine, clock, valueCenterX, 382, valueFontSize, 0xf4d88f, valueFont);

    snprintf(buf, sizeof(buf), "%d / %d", m_summary.enemiesDefeated, m_summary.totalEnemies);
    std::string enemies = buf;
    drawCenteredForegroundText(engine, enemies, valueCenterX, 466, valueFontSize, 0xf4d88f, valueFont);

    snprintf(buf, sizeof(buf), "%d", m_summary.score);
    std::string score = buf;
    drawCenteredForegroundText(engine, score, valueCenterX, 550, valueFontSize, 0xf4d88f, valueFont);

    std::string nameDisplay;
    for (std::size_t i = 0; i < m_sName.size(); ++i)
    {
        if (i > 0) nameDisplay += " ";
        nameDisplay += m_sName[i];
    }
    if (!nameDisplay.empty()) nameDisplay += " ";
    nameDisplay += "_";

    const int nameFontSize = scaledY(engine, 56);
    int nameX = scaledX(engine, 768) - approxTextWidth(nameDisplay, nameFontSize) / 2;
    engine->drawForegroundString(
        nameX,
        scaledY(engine, 705),
        nameDisplay.c_str(), 0xf7f7f7, nameFont);

    if (m_bSaved)
        engine->drawForegroundString(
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

    if (iKeyCode == SDLK_BACKSPACE || iKeyCode == SDLK_DELETE)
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
