#include "common.h"
#include "PR/os.h"
#include "types/app.h"
#include "types/game.h"
#include "types/heap.h"
#include "types/game_state.h"
#include "types/cinema_state.h"
#include "types/level_state.h"
#include "types/pre_game_state.h"
#include "types/front_end_state.h"
#include "types/mem_card_state.h"
#include "types/paper_state.h"
#include "types/session_runner.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/game_close_archives.h"
#include "src/seg2/game_session.h"
#include "src/seg2/session_runner.h"
#include "src/seg2/game_state_machine.h"
#include "src/seg2/game_state.h"
#include "src/seg2/cinema_state.h"
#include "src/seg2/level_state.h"
#include "src/seg2/pregame_state.h"
#include "src/seg2/front_end_state.h"
#include "src/seg2/memcard_state.h"
#include "src/seg2/paper_state.h"

static SessionRunner* sSessionRunner;

void Game_RunState(GameSubContext* self) {
    s32 state;
    s32 var_s0;
    N64ControllerSystem* controllers;
    GameState* child;
    N64App* app;

    sSessionRunner = new SessionRunner;
    if (self->getNextState() == 7) {
        app = gGameContextPtr->app;
        controllers = app->getControllerSystem();
        if (self->bootRepairTried == 0) {
            var_s0 = 0;
            if (GameState_IsStartHeldAtBoot() == 0 && self->autoRun == 0) {
                var_s0 = (u32)controllers->count > 0U;
            }
            if (var_s0 != 0) {
#if defined(VERSION_PAL)
                if (osTvType != 1 && osTvType != 2) {
#else
                if (osTvType != 0) {
#endif
                    self->setNextState(1);
                    if (self->skipCinemas == 0) {
                        self->setNextState(6);
                    }
                    if (self->useFrontEnd == 0) {
                        self->setNextState(5);
                    }
                } else {
                    self->pakMenuAtBoot = 1;
                }
            } else {
                self->pakMenuAtBoot = 1;
            }
        }
    }
    self->advanceState();
    gHeapPool.initHeap(gSoundBankHeap);
    child = NULL;
    state = self->getState();
    switch (state) {
        case 5:
            child = new LevelState;
            break;
        case 4:
            child = new PreGameState;
            break;
        case 3:
            child = new PaperState;
            break;
        case 1:
            child = new FrontEndState;
            break;
        case 7:
            child = new MemCardState;
            break;
        case 6:
            child = new CinemaState;
            break;
    }
    gGameSubContext->createHelpers();
    if (child != NULL) {
        child->state = state;
    }
    sSessionRunner->child = child;
    sSessionRunner->begin(self);
    if (child != NULL) {
        child->enter();
    }
    Game_CloseArchives((s32)gGameSession);
#if defined(VERSION_PAL)
    if (osTvType == 0) {
        osViSetYScale(0.833f);
    }
    osViBlack(0);
#endif
    sSessionRunner->run();
    if (child != NULL) {
        child->exit();
        delete child;
    }
    sSessionRunner->end();
    delete sSessionRunner;
}
