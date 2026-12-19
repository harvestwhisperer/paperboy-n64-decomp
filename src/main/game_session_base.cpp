#include "common.h"
#include "types/game_session_base.h"

u32 GameSessionBase::isActive() {
    return active;
}

void GameSessionBase::func_80008294() {
    unkC = 0;
}

GameSessionBase::GameSessionBase() {
    active = 0;
}

void GameSessionBase::activate() {
    active = 1;
    unkC = 0;
}

void GameSessionBase::deactivate() {
    active = 0;
    unkC = 0;
}

GameSessionBase::~GameSessionBase() {
}
