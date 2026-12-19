#ifndef SESSION_RUNNER_H
#define SESSION_RUNNER_H

#include "common.h"

class GameSubContext;
class GameSession;
class GameState;

// The 0xC-byte object Game_RunState creates for each game state (paperboy-n64 `SceneNode`): it
// makes the game session (GameSession) for the state, runs it, and destroys it. Its one
// instance is gSessionRunner. session_runner.
class SessionRunner {
  public:
    /* 0x00 */ GameSubContext* sub;
    /* 0x04 */ GameSession* session;
    /* 0x08 */ GameState* child;  // the state object

    SessionRunner();
    ~SessionRunner();

    void end();
    void run();
    void begin(GameSubContext* sub);
};
SIZE_ASSERT(SessionRunner, 0xC);

#endif
