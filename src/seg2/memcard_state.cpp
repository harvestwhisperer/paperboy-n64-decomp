#include "common.h"
#include "types/round_clock.h"
#include "types/app.h"
#include "types/game.h"
#include "types/sound_front_end.h"
#include "types/mem_card_state.h"
#include "types/track_obj_manager.h"
#include "types/level_table.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "src/main/music_player.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/memcard_state.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

MemCardState::MemCardState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    prepareSeg3();
}

MemCardState::~MemCardState() {
}

// Starts the start-up Controller Pak check ("MEMCARD.LDB"): the licence screen, "no
// controller", the front end, the game state 6, or the Controller Pak screen.
void MemCardState::enter() {
    char name[16];
    char levelName[8];
    GameSubContext* sub = gGameSubContext;

    GameState::enter();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    getLevelName(gLevelTable->levels[sub->levelIndex], levelName);
    Name8_ToString(name, levelName);
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    if (gGameContextPtr->unk10) {
        ldb->load("UI", "MEMCARD.LDB");
    } else {
        ldb->load("UI", "MEMCARD.LDF");
    }
    char dbName[8];
    Name8_Copy(dbName, "MEMCARD");
    Name8_ToBaseName(ldb->unk6C, dbName);
    ui->usePakCheckActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 1, 1);
    gRoundClock->setPaused(1);
    N64ControllerSystem* controllers = gGameContextPtr->unk48->getControllerSystem();
#if defined(VERSION_PAL)
    if (!gPakSaveMenu->isPal()) {
#else
    if (gPakSaveMenu->isPal()) {
#endif
        gUiManager->showScreen("LIC0");
    } else if (controllers->count == 0) {
        gUiManager->showScreen("NC00");
    } else {
        PakSaveMenu* menu = gPakSaveMenu;
        if (menu->wasPakSwapped()) {
            GameSubContext* s = gGameSubContext;
            s->setNextState(1);
            s->unk100 = 1;
        } else if (!menu->isPakReady()) {
            GameSubContext* s = gGameSubContext;
            s->setNextState(6);
            s->unk100 = 1;
        } else {
            gUiManager->showScreen("MCB0");
        }
    }
    ColorRGBA black;
    memset(&black, 0, 4);
    black.a = 0xFF;
    trackObjs()->setClearColor(black);
    gMusicPlayer->stop();
}

void MemCardState::exit() {
    ldb->clear();
    delete ldb;
    delete unk18;
    ui->destroyElements();
    delete ui;
    TextRenderer_Release(unk1C);
    delete unk1C;
    delete names;
    GameState::exit();
}

void MemCardState::draw() {
}

// Leaves for the front end (state 1), or state 6 / 5 when GameSubContext::unk5B4 / unk11C are
// clear.
void MemCardState_Leave(MemCardState*) {
    GameSubContext* sub = gGameSubContext;
    GameSubContext* s = sub;
    sub->setNextState(1);
    if (sub->unk5B4 == 0) {
        sub->setNextState(6);
    }
    if (sub->unk11C == 0) {
        sub->setNextState(5);
    }
    s->unk100 = 1;
}

void MemCardState::update(s32 dt) {
    GameState::update(dt);
}
