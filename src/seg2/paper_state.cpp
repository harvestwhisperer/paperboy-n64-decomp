#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/paper_state.h"
#include "types/track_obj_manager.h"
#include "types/level_table.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/world_level_db.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "types/effect_master.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/paper_state.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/world_level_db.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"
#include "src/seg2/effect_master.h"

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

PaperState::PaperState() {
    ui = NULL;
    ldb = NULL;
    commands = NULL;
    text = NULL;
    names = NULL;
    sceneDb = NULL;
    prepareSeg3();
}

PaperState::~PaperState() {
}

// Starts the paper screen: "PAPER.LDB", then the level's `LEVELS\<name>.LDB` ("STBASIC").
void PaperState::enter() {
    char path[0x400];
    char name[16];
    char levelName[8];
    ColorRGBA black;

    GameState::enter();
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xFF;
    trackObjs()->setClearColor(black);
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    ui->saveCamera();
    GameSubContext* sub = &gGameContextPtr->subContext;
    getLevelName(gLevelTable->levels[sub->levelIndex], levelName);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->levelName, name);
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    ldb->load("UI", "PAPER.LDB");
    char dbName[8];
    Name8_Copy(dbName, "PAPER");
    Name8_ToBaseName(ldb->dbName, dbName);
    ui->usePaperActions();
    ui->startObjects();
    text = new TextRenderer;
    text->init(1, 5);
    sceneDb = new WorldLevelDb;
    strcpy(path, "LEVELS\\");
    strcat(path, gHeadlineDb->pageName);
    strcat(path, ".LDB");
    sceneDb->load(path, "STBASIC");
    gEffectMaster->loadResources();
    gRoundClock->setPaused(1);
    gUiManager->showScreen("SPNP");
    ui->saveCamera();
}

void PaperState::exit() {
    ldb->clear();
    delete ldb;
    delete commands;
    ui->destroyElements();
    delete ui;
    text->release();
    delete text;
    delete names;
    sceneDb->clear();
    delete sceneDb;
    GameState::exit();
}

void PaperState::update(s32 dt) {
    GameState::update(dt);
}

void PaperState::draw() {
}
