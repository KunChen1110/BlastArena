#pragma once
#include "BaseEngine.h"
#include "GameState.h"
#include "GameOutcome.h"
#include <memory>
#include <vector>
#include <utility>

class PlayingState;

class Scykc5Engine : public BaseEngine
{
public:
    Scykc5Engine();

    // Forwarding methods (called by Player, Bomb objects)
    void tryPlaceBomb(int tileX, int tileY);
    void explodeAt(int tileX, int tileY, int range = 1, BombOwner owner = BombOwner::Player);
    void checkPlayerCartCollision();
    void enemyPlaceBomb(int tileX, int tileY, int range = 1);

    // State transition helpers (called by states)
    void setState(std::unique_ptr<GameState> s);
    void transitionToPlaying();
    void transitionToMenu();
    void transitionToWin(const WinSummary& summary = WinSummary());
    void transitionToLose(const LoseSummary& summary = LoseSummary());
    void transitionToPaused();
    void transitionToResume();
    void transitionToNameEntry(int score);
    void transitionToPlayingFromSave();
    void transitionToHowToPlay();

    // Score/timing
    int  getScore() const { return m_iScore; }
    void addScore(int n) { m_iScore += n; }
    void setScore(int n) { m_iScore = n; }

    // Scrolling background control (used by MenuState)
    void setScrollBackground(bool b) { m_bScrollBackground = b; }
    void setScrollOffset(int off)    { m_iScrollOffset = off; }

    // Access the playing state's game logic (used by forwarding methods)
    PlayingState* getPlayingState() { return m_pPlayingState; }

    // These must be public because Player.cpp calls virtDrawStringsOnTop directly
    void virtSetupBackgroundBuffer() override;
    void virtDrawStringsOnTop() override;
    void virtDrawStringsUnderneath() override;
    void copyAllBackgroundBuffer() override;
    void virtMainLoopDoBeforeUpdate() override;
    bool virtCheckForUpdateTime(void) override;

private:
    void virtMouseDown(int iButton, int iScreenX, int iScreenY) override;
    void virtKeyDown(int iKeyCode) override;
    int  virtInitialise() override;
    int  virtInitialiseObjects() override;

    std::unique_ptr<GameState> m_pCurrentState;
    PlayingState* m_pPlayingState = nullptr;  // raw non-owning pointer for forwarding

    int m_iScore = 0;
    bool m_bScrollBackground = false;
    int  m_iScrollOffset = 0;
};
