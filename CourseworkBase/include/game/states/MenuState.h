#pragma once
#include "GameState.h"
#include "AlphaImage.h"

class MenuState : public GameState
{
public:
    MenuState();
    ~MenuState();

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
    AlphaImage m_skyLayer;
    AlphaImage m_middleLayer;
    AlphaImage m_topLayer;
    int m_iSkyOffset = 0;
    int m_iLastScrollTime = 0;

    void drawScaledLayer(Scykc5Engine* engine, const AlphaImage& image, DrawingSurface* surface) const;
};
