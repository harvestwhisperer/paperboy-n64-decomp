#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/game_session.h"
#include "types/level_table.h"
#include "src/main/music_player.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_session_frame.h"
#include "src/seg2/game_session.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/route_map.h"

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1700);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1708);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1710);

INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1718);

INCLUDE_ASM("src/seg2/game_session_frame", func_800BD7E0);

INCLUDE_ASM("src/seg2/game_session_frame", update__11GameSession);

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/game_session_frame", D_800B1930);
#endif

// Starts the current level: its name into GameSubContext::unk17C, then state 6 (with the
// level's name as the cinema to play) for a kind-7 level before GameSubContext::unk5B4 is set,
// else state 5 with a random track (0x26..0x30) of music.
#ifdef NON_MATCHING
void GameSession::startLevel() {  // differs: unverified
    char name[16];
    char levelName[8];
    char cinema[0x80];
    GameSubContext* sub = gGameSubContext;

    sub->unk100 = 1;
    gRoundClock->setPaused(1);
    LevelInfo* level = gLevelTable->levels[sub->unkE4];
    Name8_ToBaseName(levelName, level->name);
    Name8_ToString(name, levelName);
    strcpy(sub->unk17C, name);
    if (sub->unk5B4 == 0 && level->unk24 == 7) {
        sub->setNextState(6);
        sub->unk5B0 = 5;
        strcpy(cinema, sub->unk17C);
        strcpy(sub->unk1B0, cinema);
    } else {
        sub->setNextState(5);
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        sub->unkF0 = (u16)(gRandTable[gRandIndex] % 11) + 0x26;
        gMusicPlayer->play(sub->unkF0, 0);
    }
    if (sub->unkE4 == 0) {
        gRouteMap->loadHouses();
    }
}
#else
INCLUDE_ASM("src/seg2/game_session_frame", startLevel__11GameSession);
#endif

void func_800BE8D8(void) {
    gGameSubContext->unk100 = 1;
}

void GameSession::run() {
    runFrame();
}

void GameSession::func_800BE914(s32 v) {
    unk88 = v;
}

s32 GameSession::getPauseMenuState() {
    return unk90;
}

GameSession* GameSession_Get(void) {
    return gGameSession;
}
