#pragma once
#include "GameState.h"
#include "AlphaImage.h"
#include <memory>

class PausedState : public GameState
{
public:
    explicit PausedState(std::unique_ptr<GameState> suspended);
    ~PausedState() {}

    std::unique_ptr<GameState> releaseSuspendedState();
    std::unique_ptr<GameState> releaseSuspendedStateForResume() override;
    bool freezesUpdateTime() const override { return true; }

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
    std::unique_ptr<GameState> m_pSuspendedState;
    AlphaImage m_imgPausePanel;
};
