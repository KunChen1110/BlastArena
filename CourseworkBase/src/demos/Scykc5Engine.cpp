#include "header.h"
#include "Scykc5Engine.h"
#include "PlayingState.h"
#include "MenuState.h"
#include "WinState.h"
#include "LoseState.h"
#include "PausedState.h"

Scykc5Engine::Scykc5Engine()
{
    m_pCurrentState = std::unique_ptr<GameState>(new MenuState());
    m_pPlayingState = nullptr;
    // Do NOT call setState here - SDL not initialized yet
}

int Scykc5Engine::virtInitialise()
{
    // SDL is now initialized — safe to call onEnter
    m_pCurrentState->onEnter(this);
    return BaseEngine::virtInitialise();
}

void Scykc5Engine::setState(std::unique_ptr<GameState> s)
{
    if (m_pCurrentState) m_pCurrentState->onExit(this);
    m_pPlayingState = dynamic_cast<PlayingState*>(s.get());
    m_pCurrentState = std::move(s);
    m_pCurrentState->onEnter(this);
    lockAndSetupBackground();
    virtInitialiseObjects();
}

void Scykc5Engine::virtSetupBackgroundBuffer()
{
    if (m_pCurrentState) m_pCurrentState->drawBackground(this);
}

void Scykc5Engine::virtDrawStringsOnTop()
{
    if (m_pCurrentState) m_pCurrentState->drawHUD(this);
}

void Scykc5Engine::virtDrawStringsUnderneath()
{
    if (m_pCurrentState) m_pCurrentState->drawUnderneath(this);
}

int Scykc5Engine::virtInitialiseObjects()
{
    if (m_pCurrentState) return m_pCurrentState->setupObjects(this);
    return 0;
}

void Scykc5Engine::virtKeyDown(int iKeyCode)
{
    if (m_pCurrentState) m_pCurrentState->onKeyDown(this, iKeyCode);
}

void Scykc5Engine::virtMouseDown(int iButton, int iScreenX, int iScreenY)
{
    if (m_pCurrentState) m_pCurrentState->onMouseDown(this, iButton, iScreenX, iScreenY);
}

void Scykc5Engine::tryPlaceBomb(int tileX, int tileY)
{
    if (m_pPlayingState) m_pPlayingState->tryPlaceBomb(this, tileX, tileY);
}

void Scykc5Engine::explodeAt(int tileX, int tileY, int range)
{
    if (m_pPlayingState) m_pPlayingState->explodeAt(this, tileX, tileY, range);
}

void Scykc5Engine::checkPlayerCartCollision()
{
    if (m_pPlayingState) m_pPlayingState->checkPlayerEnemyCollision(this);
}

// State transitions
void Scykc5Engine::transitionToPlaying()
{
    setScore(0);
    setState(std::unique_ptr<GameState>(new PlayingState()));
}

void Scykc5Engine::transitionToMenu()
{
    setState(std::unique_ptr<GameState>(new MenuState()));
}

void Scykc5Engine::transitionToWin(int score)
{
    setState(std::unique_ptr<GameState>(new WinState(score)));
}

void Scykc5Engine::transitionToLose()
{
    setState(std::unique_ptr<GameState>(new LoseState()));
}

void Scykc5Engine::transitionToPaused()
{
    setState(std::unique_ptr<GameState>(new PausedState()));
}

void Scykc5Engine::transitionToResume()
{
    // Phase 1: resume by starting a fresh PlayingState (Phase 9 will restore properly)
    setState(std::unique_ptr<GameState>(new PlayingState()));
}
