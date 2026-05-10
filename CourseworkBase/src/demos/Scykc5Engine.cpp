#include "header.h"
#include "Scykc5Engine.h"
#include "PlayingState.h"
#include "MenuState.h"
#include "WinState.h"
#include "LoseState.h"
#include "PausedState.h"
#include "NameEntryState.h"
#include "HowToPlayState.h"
#include "ModeSelectionState.h"
#include "HighScoreState.h"
#include "SaveManager.h"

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
    resetPrimaryBackgroundSurface();
    setScrollBackground(false);
    if (m_pCurrentState) m_pCurrentState->onExit(this);
    m_pPlayingState = s ? s->asPlayingState() : nullptr;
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

void Scykc5Engine::virtMouseWheel(int x, int y, int which, int timestamp)
{
    (void)x;
    (void)which;
    (void)timestamp;
    if (m_pCurrentState)
        m_pCurrentState->onMouseWheel(this, y);
}

void Scykc5Engine::tryPlaceBomb(int tileX, int tileY)
{
    if (m_pPlayingState) m_pPlayingState->tryPlaceBomb(this, tileX, tileY);
}

void Scykc5Engine::explodeAt(int tileX, int tileY, int range, BombOwner owner)
{
    if (m_pPlayingState) m_pPlayingState->explodeAt(this, tileX, tileY, range, owner);
}

void Scykc5Engine::enemyPlaceBomb(int tileX, int tileY, int range)
{
    if (m_pPlayingState) m_pPlayingState->enemyPlaceBomb(this, tileX, tileY, range);
}

// State transitions
void Scykc5Engine::transitionToPlaying()
{
    transitionToPlaying(m_currentGameMode);
}

void Scykc5Engine::transitionToPlaying(GameMode mode)
{
    setScore(0);
    m_currentGameMode = mode;
    setState(std::unique_ptr<GameState>(new PlayingState(false, getGameModeConfig(mode))));
}

void Scykc5Engine::transitionToPlayingFromSave()
{
    GameSnapshot snap;
    if (SaveManager::loadGameState(SaveManager::SAVE_PATH, snap))
        m_currentGameMode = (GameMode)snap.gameMode;
    else
        m_currentGameMode = GameMode::Hard;
    setState(std::unique_ptr<GameState>(new PlayingState(true, getGameModeConfig(m_currentGameMode))));
}

void Scykc5Engine::transitionToMenu()
{
    setState(std::unique_ptr<GameState>(new MenuState()));
}

void Scykc5Engine::transitionToModeSelection()
{
    setState(std::unique_ptr<GameState>(new ModeSelectionState()));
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

void Scykc5Engine::transitionToHighScores()
{
    setState(std::unique_ptr<GameState>(new HighScoreState()));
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
    if (!m_pCurrentState)
        return;

    m_pCurrentState->onExit(this);
    std::unique_ptr<GameState> resumed = m_pCurrentState->releaseSuspendedStateForResume();
    if (!resumed)
        return;

    m_pCurrentState = std::move(resumed);
    m_pPlayingState = m_pCurrentState->asPlayingState();
    unpause();
    resetPrimaryBackgroundSurface();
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
    if (m_pCurrentState && m_pCurrentState->freezesUpdateTime())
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
    // Copy from a shifted source window, wrapping around the right edge.
    getForegroundSurface()->copyRectangleFrom(
        getBackgroundSurface(), 0, 0, w - off, h, off, 0);
    if (off > 0)
        getForegroundSurface()->copyRectangleFrom(
            getBackgroundSurface(), w - off, 0, off, h, -(w - off), 0);
}

void Scykc5Engine::virtCreateSurfaces()
{
    BaseEngine::virtCreateSurfaces();
    m_winBackgroundSurfaces.clear();
    for (int i = 0; i < 5; ++i)
    {
        std::unique_ptr<DrawingSurface> surface(new DrawingSurface(this));
        surface->createSurface(m_iWindowWidth, m_iWindowHeight);
        m_winBackgroundSurfaces.push_back(std::move(surface));
    }
}

void Scykc5Engine::resetPrimaryBackgroundSurface()
{
    m_pBackgroundSurface = &m_oTheBackgroundSurface;
}

DrawingSurface* Scykc5Engine::getAnimatedBackgroundSurface(int index)
{
    if (index < 0 || index >= (int)m_winBackgroundSurfaces.size())
        return nullptr;
    return m_winBackgroundSurfaces[(std::size_t)index].get();
}

void Scykc5Engine::switchAnimatedBackgroundSurface(int index)
{
    DrawingSurface* surface = getAnimatedBackgroundSurface(index);
    if (surface)
        m_pBackgroundSurface = surface;
}
