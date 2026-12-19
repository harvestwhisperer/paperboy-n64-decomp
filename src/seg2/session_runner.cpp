#include "common.h"
#include "types/gol_stream.h"
#include "types/game_session.h"
#include "types/session_runner.h"
#include "src/seg2/session_runner.h"

SessionRunner* gSessionRunner = NULL;

SessionRunner::SessionRunner() {
    sub = NULL;
    child = NULL;
    gSessionRunner = this;
}

SessionRunner::~SessionRunner() {
    gSessionRunner = NULL;
}

// Starts the state: makes the session and lets it create its subsystems.
void SessionRunner::begin(GameSubContext* s) {
    session = new GameSession;
    sub = s;
    GolStream::setCurrentDir("GameData");
    session->activate();
    session->create("paperboy.udb", 1);
}

void SessionRunner::run() {
    session->run();
}

// Ends the state: the session's vfunc17 (destroy its subsystems), then deletes it.
void SessionRunner::end() {
    GolStream::setCurrentDir(NULL);
    session->destroy();
    session->deactivate();
    delete session;
    sub = NULL;
}

RODATA_JUNK("0x00, 0x00, 0x00");
