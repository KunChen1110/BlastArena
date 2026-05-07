#pragma once
#include "GameState.h"
#include "AlphaImage.h"

enum class LoseCause
{
    Enemy,
    Self
};

struct LoseSummary
{
    LoseCause cause = LoseCause::Self;
    int elapsedSeconds = 0;
    int enemiesDefeated = 0;
    int totalEnemies = 3;
    int cratesDestroyed = 0;
};

class LoseState : public GameState
{
public:
    explicit LoseState(const LoseSummary& summary = LoseSummary()) : m_summary(summary) {}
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

private:
    LoseSummary m_summary;
    AlphaImage m_imgPanel;

    int panelX(Scykc5Engine* engine) const;
    int panelY() const;
    int panelW() const;
    int panelH() const;
    bool isRetryButton(int x, int y, Scykc5Engine* engine) const;
    bool isMenuButton(int x, int y, Scykc5Engine* engine) const;
    void drawDungeonBackdrop(Scykc5Engine* engine);
};
