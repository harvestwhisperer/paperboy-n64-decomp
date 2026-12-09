#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/game_session.h"
#include "types/level_table.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/round_clock.h"

// Calls func_800CF644 when GameSubContext::unkD4 is set and the current level's unk54 too.
void GameSession::stopRoundClock() {
    GameSubContext* sub = gGameSubContext;
    LevelInfo* level = unk48->levels[sub->levelIndex];
    if (sub->unkD4 != 0 && level->unk54 != 0) {
        unk28->func_800CF644(this);
    }
}
