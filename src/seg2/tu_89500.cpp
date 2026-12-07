#include "common.h"
#include "types/game.h"
#include "types/game_session.h"
#include "types/level_state.h"
#include "types/track_obj_manager.h"
#include "types/level_table.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/game_object.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/tutorial.h"
#include "types/text_renderer.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_86D20.h"
#include "src/seg2/tu_89500.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_B2220.h"
#include "src/seg2/tu_BFF50.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_89500", D_800B1C90);

// Starts a level: the UI, "MT.LDB" (".LDF" from the development build's files), the level's
// background colour.
#ifdef NON_MATCHING
void LevelState::enter() {  // differs: levelName's address not kept in a saved register (the ROM keeps it)
    char levelName[8];
    char name[16];

    GameState::enter();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    GameContext* game = gGameContextPtr;
    LevelTable* table = gLevelTable;
    GameSubContext* sub = &game->unk54;
    LevelInfo* level = table->levels[sub->unkE4];
    Name8_ToBaseName(levelName, level->name);
    Name8_ToString(name, levelName);
    strcpy(game->unk54.unk17C, name);
    gInputRouter->setDeadZone(1.0f);
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    ldb->load("UI", gGameContextPtr->unk10 ? "MT.LDB" : "MT.LDF");
    char dbName[8];
    Name8_Copy(dbName, "MT");
    Name8_ToBaseName(ldb->name, dbName);
    ui->useLevelActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 0, 1);
    ui->setTimeValue(0);
    gHeadlineDb->unk84 = 0;
    if (sub->unk12C != 0) {
        strcpy(sub->unk110, "LV1");
        sub->unk12C = 0;
    }
    s32 kind = level->unk24;
    s32 index = sub->unkE4;
    if (kind == 2 || kind == 4) {
        gRouteMap->collectMarkers(kind);
    } else if (index == 0x18) {
        gRouteMap->placeHersHouse(kind);
    }
    ui->unk74 = 1;
    gRouteMap->loadLevelMap();
    if (sub->unk168 == 0 && sub->unk164 == 0 && index == 0) {
        unk24 = new Tutorial;
        unk24->start(0);
    }
    sub->unk5DC = (u32)level;
    gObjectNameTable->find("BG")->setVertexColors(&level->unk44, 4);
    gTrackObjManager->setClearColor(*(ColorRGBA*)&level->unk44);
    table->beginRoundSummary();
    sub->unk5F0 = 0;
    gGameSession->unk88 = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_89500", enter__10LevelState);
#endif

void LevelState::exit() {
    gInputRouter->setDeadZone(1.0f);
    if (gGameSubContext->unk5F0 == 0) {
        LevelTable* table = gLevelTable;
        table->storeResults();
        table->enterHighScore(table->unk68 + table->getExtraScore());
        table->storeGoalMet();
        table->endRoundSummary();
    }
    if (unk24 != NULL) {
        unk24->release();
        delete unk24;
    }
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

void LevelState::draw() {
}

void LevelState::update(s32 dt) {
    GameState::update(dt);
    if (unk24 != NULL) {
        unk24->update(dt);
    }
}

INCLUDE_RODATA("src/seg2/tu_89500", _vt.10LevelState);

LevelState::~LevelState() {
}

LevelState::LevelState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    prepareSeg3();
}

s32 LevelState::isInGame() {
    return 1;
}

s32 LevelState::loadsLevelData() {
    return 1;
}

s32 LevelState::usesSeg3() {
    return 0;
}

#if defined(VERSION_PAL)
INCLUDE_ASM("src/seg2/tu_89500", func_pal_800C1794);
#endif
