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

// Starts the pre-game screen: the UI, the level's name, "PREGAME.LDB", screen "NEIG".
#ifdef NON_MATCHING
void PreGameState::enter() {  // differs: keeps levelName's address in $s0 (the ROM recomputes it)
    char name[16];
    char levelName[8];
    char dbName[8];

    GameState::enter();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    ui->saveCamera();
    LevelInfo* level = gLevelTable->levels[gGameContextPtr->unk54.levelIndex];
    Name8_ToBaseName(levelName, level->name);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->unk17C, name);
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    ldb->load("UI", "PREGAME.LDB");
    Name8_Copy(dbName, "PREGAME");
    Name8_ToBaseName(ldb->name, dbName);
    ui->usePreGameActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 1, 3);
    RouteMap* obj = gRouteMap;
    if (level->kind == 0) {
        obj->loadHouses();
        obj->loadNeighborhoodMap();
    }
    gRoundClock->setPaused(1);
    ui->showScreen("NEIG");
    ui->unk70 = 1;
    ui->saveCamera();
}
#else
INCLUDE_ASM("src/seg2/pregame_state", enter__12PreGameState);
#endif

void PreGameState::draw() {
}

void PreGameState::update(s32 dt) {
    GameState::update(dt);
}

void PreGameState::exit() {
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

INCLUDE_RODATA("src/seg2/pregame_state", _vt.12PreGameState);

PreGameState::~PreGameState() {
}

PreGameState::PreGameState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    prepareSeg3();
}
