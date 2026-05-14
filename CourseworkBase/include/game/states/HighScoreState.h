#pragma once

#include "AlphaImage.h"
#include "GameState.h"
#include "ScoreZoomFilter.h"
#include "SaveManager.h"
#include <vector>

class HighScoreState : public GameState
{
public:
    HighScoreState();

    void onEnter(Scykc5Engine* engine) override;
    void onExit(Scykc5Engine* engine) override;
    void drawBackground(Scykc5Engine* engine) override;
    void drawHUD(Scykc5Engine* engine) override;
    void drawUnderneath(Scykc5Engine* engine) override;
    int setupObjects(Scykc5Engine* engine) override;
    void onKeyDown(Scykc5Engine* engine, int iKeyCode) override;
    void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) override;
    void onMouseWheel(Scykc5Engine* engine, int wheelY) override;
    void update(Scykc5Engine* engine, int iCurrentTime) override;

private:
    AlphaImage m_background;
    AlphaImage m_instruction;
    AlphaImage m_minimap;
    std::vector<ScoreEntry> m_scores;
    ScoreZoomFilter m_filter;
    int m_scrollX;
    int m_scrollY;
    int m_zoomPercent;
    int m_minZoomPercent;
    int m_windowW;
    int m_windowH;

    void clampView();
    void redraw(Scykc5Engine* engine);
    void drawScoresOnPlaque(Scykc5Engine* engine);
    void drawFixedOverlays(Scykc5Engine* engine);
};
