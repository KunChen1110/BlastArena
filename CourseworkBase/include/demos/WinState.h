#pragma once
#include "GameState.h"
#include "AlphaImage.h"
#include "GameOutcome.h"
#include <string>
#include <vector>

class WinState : public GameState
{
public:
    explicit WinState(const WinSummary& summary);
    ~WinState() {}

    void onEnter(Scykc5Engine* engine) override;
    void onExit(Scykc5Engine* engine) override;
    void drawBackground(Scykc5Engine* engine) override;
    void drawHUD(Scykc5Engine* engine) override;
    void drawUnderneath(Scykc5Engine* engine) override;
    int  setupObjects(Scykc5Engine* engine) override;
    void onKeyDown(Scykc5Engine* engine, int iKeyCode) override;
    void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) override;
    void update(Scykc5Engine* engine, int iCurrentTime) override;

private:
    WinSummary m_summary;
    AlphaImage m_imgPanel;
    std::vector<AlphaImage> m_fireworkFrames;
    int m_iFireworkFrame = 0;
    int m_iLastFireworkFrameTime = 0;
    std::string m_sName;
    bool m_bSaved = false;

    static const int MAX_NAME_LEN = 10;

    bool isMenuButton(int x, int y, Scykc5Engine* engine) const;
    bool isPlayAgainButton(int x, int y, Scykc5Engine* engine) const;
    void saveScore(Scykc5Engine* engine);
    void redraw(Scykc5Engine* engine);
    void rebuildAnimatedBackgrounds(Scykc5Engine* engine);
    void drawScoreOverlay(Scykc5Engine* engine);
};
