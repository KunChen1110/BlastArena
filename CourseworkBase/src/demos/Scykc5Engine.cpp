#include "header.h"
#include "Scykc5Engine.h"
#include "PlayingState.h"
#include "MenuState.h"
#include "WinState.h"
#include "LoseState.h"
#include "PausedState.h"
#include "NameEntryState.h"
#include "HowToPlayState.h"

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
    if (isPaused())
        unpause();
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

void Scykc5Engine::explodeAt(int tileX, int tileY, int range, BombOwner owner)
{
    if (m_pPlayingState) m_pPlayingState->explodeAt(this, tileX, tileY, range, owner);
}

void Scykc5Engine::checkPlayerCartCollision()
{
    // Contact collision removed - only bombs kill now
}

void Scykc5Engine::enemyPlaceBomb(int tileX, int tileY, int range)
{
    if (m_pPlayingState) m_pPlayingState->enemyPlaceBomb(this, tileX, tileY, range);
}

// State transitions
void Scykc5Engine::transitionToPlaying()
{
    setScore(0);
    setState(std::unique_ptr<GameState>(new PlayingState(false)));
}

void Scykc5Engine::transitionToPlayingFromSave()
{
    setState(std::unique_ptr<GameState>(new PlayingState(true)));
}

void Scykc5Engine::transitionToMenu()
{
    setState(std::unique_ptr<GameState>(new MenuState()));
}

void Scykc5Engine::transitionToWin(const WinSummary& summary)
{
    setState(std::unique_ptr<GameState>(new WinState(summary)));
}

void Scykc5Engine::transitionToLose(const LoseSummary& summary)
{
    if (!m_pCurrentState)
        return;

    pause();
    std::unique_ptr<GameState> suspended = std::move(m_pCurrentState);
    m_pPlayingState = nullptr;
    m_pCurrentState = std::unique_ptr<GameState>(new LoseState(summary, std::move(suspended)));
    m_pCurrentState->onEnter(this);
    lockAndSetupBackground();
    redrawDisplay();
}

void Scykc5Engine::transitionToHowToPlay()
{
    setState(std::unique_ptr<GameState>(new HowToPlayState()));
}

void Scykc5Engine::transitionToPaused()
{
    if (!m_pCurrentState)
        return;

    pause();
    std::unique_ptr<GameState> suspended = std::move(m_pCurrentState);
    m_pPlayingState = nullptr;
    m_pCurrentState = std::unique_ptr<GameState>(new PausedState(std::move(suspended)));
    m_pCurrentState->onEnter(this);
    lockAndSetupBackground();
    redrawDisplay();
}

void Scykc5Engine::transitionToResume()
{
    PausedState* paused = dynamic_cast<PausedState*>(m_pCurrentState.get());
    if (!paused)
        return;

    paused->onExit(this);
    std::unique_ptr<GameState> resumed = paused->releaseSuspendedState();
    if (!resumed)
        return;

    m_pCurrentState = std::move(resumed);
    m_pPlayingState = dynamic_cast<PlayingState*>(m_pCurrentState.get());
    unpause();
    lockAndSetupBackground();
    redrawDisplay();
}

void Scykc5Engine::transitionToNameEntry(int score)
{
    setState(std::unique_ptr<GameState>(new NameEntryState(score)));
}

// Call state::update every game tick so power-up collection, bomb cleanup, etc. run
void Scykc5Engine::virtMainLoopDoBeforeUpdate()
{
    if (m_pCurrentState)
        m_pCurrentState->update(this, getModifiedTime());
}

bool Scykc5Engine::virtCheckForUpdateTime(void)
{
    if (dynamic_cast<PausedState*>(m_pCurrentState.get()) != nullptr)
        return false;
    if (dynamic_cast<LoseState*>(m_pCurrentState.get()) != nullptr)
        return false;
    return BaseEngine::virtCheckForUpdateTime();
}

// Scrolling background: when m_bScrollBackground is true the menu background
// wraps horizontally using a pixel offset incremented by MenuState::update().
void Scykc5Engine::copyAllBackgroundBuffer()
{
    if (!m_bScrollBackground)
    {
        BaseEngine::copyAllBackgroundBuffer();
        return;
    }
    int w   = getWindowWidth();
    int h   = getWindowHeight();
    int off = m_iScrollOffset % w;
    if (off < 0) off += w;
    // Right part of background → left part of foreground
    getForegroundSurface()->copyRectangleFrom(
        getBackgroundSurface(), off, 0, w - off, h, 0, 0);
    // Left part of background → right part of foreground (wrap)
    if (off > 0)
        getForegroundSurface()->copyRectangleFrom(
            getBackgroundSurface(), 0, 0, off, h, w - off, 0);
}
