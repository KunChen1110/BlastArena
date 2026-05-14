#pragma once
#include "GameState.h"
#include "AlphaImage.h"
#include "GameOutcome.h"
#include <memory>

class LoseState : public GameState
{
public:
    LoseState(const LoseSummary& summary, std::unique_ptr<GameState> suspended);
    ~LoseState() {}

    void onEnter(Scykc5Engine* engine) override;
    void onExit(Scykc5Engine* engine) override;
    void drawBackground(Scykc5Engine* engine) override;
    void drawHUD(Scykc5Engine* engine) override;
    void drawUnderneath(Scykc5Engine* engine) override;
    int  setupObjects(Scykc5Engine* engine) override;
    void onKeyDown(Scykc5Engine* engine, int iKeyCode) override;
    void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) override;
    void update(Scykc5Engine* engine, int iCurrentTime) override;
    bool freezesUpdateTime() const override { return true; }

private:
    LoseSummary m_summary;
    std::unique_ptr<GameState> m_pSuspendedState;
    AlphaImage m_imgPanel;

    int panelX(Scykc5Engine* engine) const;
    int panelY() const;
    int panelW() const;
    int panelH() const;
    bool isRetryButton(int x, int y, Scykc5Engine* engine) const;
    bool isMenuButton(int x, int y, Scykc5Engine* engine) const;
};
