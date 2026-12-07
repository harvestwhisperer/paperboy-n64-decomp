#include "common.h"
#include "types/game_session_base.h"

GameSessionBase::~GameSessionBase() {
}

void GameSessionBase::deactivate() {
    unk8 = 0;
    unkC = 0;
}

void GameSessionBase::activate() {
    unk8 = 1;
    unkC = 0;
}

GameSessionBase::GameSessionBase() {
    unk8 = 0;
}

void GameSessionBase::func_80008294() {
    unkC = 0;
}

u32 GameSessionBase::isActive() {
    return unk8;
}
