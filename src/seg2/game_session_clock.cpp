#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/game_session.h"
#include "types/level_table.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/round_clock.h"

// Starts the round's ending when GameSubContext::allowClockStop and the level's allowsClockStop are set.
void GameSession::stopRoundClock() {
    GameSubContext* sub = gGameSubContext;
    LevelInfo* level = this->levels->levels[sub->levelIndex];
    if (sub->allowClockStop != 0 && level->allowsClockStop != 0) {
        roundClock->startEnding(this);
    }
}
