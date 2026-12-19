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
    commands = NULL;
    text = NULL;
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
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    if (gGameContextPtr->binaryFiles) {
        ldb->load("UI", "MEMCARD.LDB");
    } else {
        ldb->load("UI", "MEMCARD.LDF");
    }
    char dbName[8];
    Name8_Copy(dbName, "MEMCARD");
    Name8_ToBaseName(ldb->dbName, dbName);
    ui->usePakCheckActions();
    ui->startObjects();
    text = new TextRenderer;
    text->init(1, 1);
    gRoundClock->setPaused(1);
    N64ControllerSystem* controllers = gGameContextPtr->app->getControllerSystem();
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
        if (menu->isPakDamaged()) {
            GameSubContext* s = gGameSubContext;
            s->setNextState(1);
            s->stateDone = 1;
        } else if (!menu->isPakReady()) {
            GameSubContext* s = gGameSubContext;
            s->setNextState(6);
            s->stateDone = 1;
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
    delete commands;
    ui->destroyElements();
    delete ui;
    text->release();
    delete text;
    delete names;
    GameState::exit();
}

void MemCardState::draw() {
}

// Leaves for the front end (state 1), or state 6 / 5 when GameSubContext::skipCinemas / useFrontEnd are
// clear.
void MemCardState_Leave(MemCardState*) {
    GameSubContext* sub = gGameSubContext;
    GameSubContext* s = sub;
    sub->setNextState(1);
    if (sub->skipCinemas == 0) {
        sub->setNextState(6);
    }
    if (sub->useFrontEnd == 0) {
        sub->setNextState(5);
    }
    s->stateDone = 1;
}

void MemCardState::update(s32 dt) {
    GameState::update(dt);
}
