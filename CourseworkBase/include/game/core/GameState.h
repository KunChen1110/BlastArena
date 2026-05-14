#pragma once
#include <memory>

class Scykc5Engine;
class PlayingState;

class GameState
{
public:
    virtual ~GameState() {}
    virtual void onEnter(Scykc5Engine* engine) = 0;
    virtual void onExit(Scykc5Engine* engine) = 0;
    virtual void drawBackground(Scykc5Engine* engine) = 0;
    virtual void drawHUD(Scykc5Engine* engine) = 0;
    virtual void drawUnderneath(Scykc5Engine* engine) = 0;
    virtual int  setupObjects(Scykc5Engine* engine) = 0;
    virtual void onKeyDown(Scykc5Engine* engine, int iKeyCode) = 0;
    virtual void onMouseDown(Scykc5Engine* engine, int btn, int x, int y) = 0;
    virtual void update(Scykc5Engine* engine, int iCurrentTime) = 0;
    virtual void onMouseWheel(Scykc5Engine* engine, int wheelY) { (void)engine; (void)wheelY; }
    virtual bool freezesUpdateTime() const { return false; }
    virtual PlayingState* asPlayingState() { return nullptr; }
    virtual std::unique_ptr<GameState> releaseSuspendedStateForResume() { return std::unique_ptr<GameState>(); }
};
