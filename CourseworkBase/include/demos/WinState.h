#pragma once
#include "GameState.h"

class WinState : public GameState
{
public:
    explicit WinState(int score) : m_iScore(score) {}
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
    int m_iScore;
};
