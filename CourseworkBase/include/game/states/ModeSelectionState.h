#pragma once
#include "GameState.h"
#include "AlphaImage.h"
#include "GameMode.h"

class ModeSelectionState : public GameState
{
public:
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
    bool inScaledRect(Scykc5Engine* engine, int x, int y, int left, int top, int right, int bottom) const;

    AlphaImage m_bgImage;
};
