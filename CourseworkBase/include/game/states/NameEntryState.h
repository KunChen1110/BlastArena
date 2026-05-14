#pragma once
#include "GameState.h"
#include <string>

// Text-input state shown after winning.
// Player types up to 10 characters; ENTER saves to high scores and returns to menu.
class NameEntryState : public GameState
{
public:
    explicit NameEntryState(int score);
    ~NameEntryState() {}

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
    int         m_iScore;
    std::string m_sName;

    static const int MAX_NAME_LEN = 10;
};
