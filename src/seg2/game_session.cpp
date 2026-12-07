#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/game_session.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/game_session.h"

INCLUDE_RODATA("src/seg2/game_session", _vt.11GameSession);

INCLUDE_RODATA("src/seg2/game_session", D_800B19D8);

INCLUDE_RODATA("src/seg2/game_session", D_800B19E4);

// Whether controller 0 holds button 0x3000000F or 0x3000000C.
#ifdef NON_MATCHING
s32 GameSession_IsAOrStartHeld(void) {  // differs: the last test becomes sltu (the ROM branches, v0 = 1 in the delay slot)
    ControllerDevice* pad = gGameContextPtr->unk48->getControllerSystem()->entries[0];
    if (pad == NULL) {
        return 0;
    }
    pad->update(0);
    if (pad->getButtonState(0x3000000F)) {
        return 1;
    }
    if (pad->getButtonState(0x3000000C)) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/game_session", GameSession_IsAOrStartHeld);
#endif

INCLUDE_ASM("src/seg2/game_session", create__11GameSessionPCcl);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A1C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A24);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A2C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A34);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A44);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A48);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A5C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A6C);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A80);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A90);

INCLUDE_RODATA("src/seg2/game_session", D_800B1A98);

INCLUDE_RODATA("src/seg2/game_session", D_800B1AA0);

INCLUDE_RODATA("src/seg2/game_session", D_800B1AB4);

INCLUDE_RODATA("src/seg2/game_session", D_800B1ABC);

INCLUDE_RODATA("src/seg2/game_session", jtbl_800B1AC0);

INCLUDE_ASM("src/seg2/game_session", destroy__11GameSession);

void GameSession::func_800BFA74(s32, s32) {
}

void GameSession::func_800BFA7C() {
}

void GameSession::func_800BFA84() {
}

void GameSession::func_800BFA8C() {
}

GameSession::~GameSession() {
    gGameSession = NULL;
}

GameSession::GameSession() {
    unk50 = NULL;
    unk54 = NULL;
    unk58 = NULL;
    unk5C = NULL;
    unk60 = NULL;
    unk64 = NULL;
    unk68 = NULL;
    unk6C = NULL;
    gGameSession = this;
}
