#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/pre_game_state.h"
#include "types/level_table.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/text_renderer.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/pregame_state.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/text_renderer.h"

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

PreGameState::PreGameState() {
    ui = NULL;
    ldb = NULL;
    commands = NULL;
    text = NULL;
    names = NULL;
    prepareSeg3();
}

PreGameState::~PreGameState() {
}

// Starts the pre-game screen: the UI, the level's name, "PREGAME.LDB", screen "NEIG".
void PreGameState::enter() {
    char name[16];
    char levelName[8];
    char dbName[8];

    GameState::enter();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    ui->saveCamera();
    GameSubContext* sub = &gGameContextPtr->subContext;
    LevelInfo* level = gLevelTable->levels[sub->levelIndex];
    getLevelName(level, levelName);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->levelName, name);
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    ldb->load("UI", "PREGAME.LDB");
    Name8_Copy(dbName, "PREGAME");
    Name8_ToBaseName(ldb->dbName, dbName);
    ui->usePreGameActions();
    ui->startObjects();
    text = new TextRenderer;
    text->init(1, 3);
    RouteMap* obj = gRouteMap;
    if (level->kind == 0) {
        obj->loadHouses();
        obj->loadNeighborhoodMap();
    }
    gRoundClock->setPaused(1);
    ui->showScreen("NEIG");
    ui->screenShown = 1;
    ui->saveCamera();
}

void PreGameState::exit() {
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

void PreGameState::update(s32 dt) {
    GameState::update(dt);
}

void PreGameState::draw() {
}
