#include "header.h"
#include "NameEntryState.h"
#include "Scykc5Engine.h"
#include "SaveManager.h"

NameEntryState::NameEntryState(int score)
    : m_iScore(score)
    , m_sName("")
{
}

void NameEntryState::onEnter(Scykc5Engine* engine)  { (void)engine; }
void NameEntryState::onExit(Scykc5Engine* engine)   { (void)engine; }
void NameEntryState::drawHUD(Scykc5Engine* engine)  { (void)engine; }
void NameEntryState::drawUnderneath(Scykc5Engine* engine) { (void)engine; }
void NameEntryState::onMouseDown(Scykc5Engine* engine, int btn, int x, int y)
{ (void)engine; (void)btn; (void)x; (void)y; }
void NameEntryState::update(Scykc5Engine* engine, int iCurrentTime)
{ (void)engine; (void)iCurrentTime; }

void NameEntryState::drawBackground(Scykc5Engine* engine)
{
    int w = engine->getWindowWidth();
    int h = engine->getWindowHeight();

    engine->fillBackground(0x001133);

    engine->drawBackgroundString(w / 2 - 100, h / 2 - 100,
        "YOU WIN! Enter your name:", 0xFFDD00, NULL);

    char scoreBuf[64];
    snprintf(scoreBuf, sizeof(scoreBuf), "Score: %d", m_iScore);
    engine->drawBackgroundString(w / 2 - 60, h / 2 - 60,
        scoreBuf, 0xCCCCCC, NULL);

    // Show current name with blinking cursor underline
    std::string display = "Name: " + m_sName + "_";
    engine->drawBackgroundString(w / 2 - 80, h / 2,
        display.c_str(), 0xFFFFFF, NULL);

    engine->drawBackgroundString(w / 2 - 130, h / 2 + 60,
        "Press ENTER to save, DELETE to erase", 0x888888, NULL);
}

int NameEntryState::setupObjects(Scykc5Engine* engine)
{
    engine->drawableObjectsChanged();
    engine->destroyOldObjects(true);
    engine->createObjectArray(0);
    return 0;
}

void NameEntryState::onKeyDown(Scykc5Engine* engine, int iKeyCode)
{
    if (iKeyCode == SDLK_RETURN)
    {
        // Save score and return to menu
        std::string name = m_sName.empty() ? "AAA" : m_sName;
        SaveManager::addHighScore(SaveManager::HIGHSCORE_PATH, name, m_iScore);
        engine->transitionToMenu();
        return;
    }

    if (iKeyCode == SDLK_BACKSPACE || iKeyCode == SDLK_DELETE)
    {
        if (!m_sName.empty())
            m_sName.pop_back();
        engine->lockAndSetupBackground();
        return;
    }

    // Accept A-Z, a-z (stored uppercase), 0-9
    if ((int)m_sName.size() < MAX_NAME_LEN)
    {
        if (iKeyCode >= SDLK_a && iKeyCode <= SDLK_z)
        {
            m_sName += (char)('A' + (iKeyCode - SDLK_a));
            engine->lockAndSetupBackground();
        }
        else if (iKeyCode >= SDLK_0 && iKeyCode <= SDLK_9)
        {
            m_sName += (char)('0' + (iKeyCode - SDLK_0));
            engine->lockAndSetupBackground();
        }
    }
}
