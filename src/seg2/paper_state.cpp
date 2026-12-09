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

// Starts the paper screen: "PAPER.LDB", then the level's `LEVELS\<name>.LDB` ("STBASIC").
#ifdef NON_MATCHING
void PaperState::enter() {  // differs: one more saved register (the stack addresses are kept differently); gTrackObjManager loaded early
    char path[0x400];
    char name[16];
    char levelName[8];
    ColorRGBA black;

    GameState::enter();
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xFF;
    gTrackObjManager->setClearColor(black);
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    ui->saveCamera();
    Name8_ToBaseName(levelName, gLevelTable->levels[gGameContextPtr->unk54.levelIndex]->name);
    Name8_ToString(name, levelName);
    strcpy(gGameSubContext->unk17C, name);
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    ldb->load("UI", "PAPER.LDB");
    char dbName[8];
    Name8_Copy(dbName, "PAPER");
    Name8_ToBaseName(ldb->name, dbName);
    ui->usePaperActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 1, 5);
    unk24 = new WorldLevelDb;
    strcpy(path, "LEVELS\\");
    strcat(path, gHeadlineDb->unkC4);
    strcat(path, ".LDB");
    unk24->load(path, "STBASIC");
    gEffectMaster->loadResources();
    gRoundClock->setPaused(1);
    gUiManager->showScreen("SPNP");
    ui->saveCamera();
}
#else
INCLUDE_ASM("src/seg2/paper_state", enter__10PaperState);
INCLUDE_RODATA("src/seg2/paper_state", D_800B1EC8);
INCLUDE_RODATA("src/seg2/paper_state", D_800B1ED0);
INCLUDE_RODATA("src/seg2/paper_state", D_800B1ED8);
INCLUDE_RODATA("src/seg2/paper_state", D_800B1EE0);
#endif

void PaperState::draw() {
}

void PaperState::update(s32 dt) {
    GameState::update(dt);
}

void PaperState::exit() {
    ldb->clear();
    delete ldb;
    delete unk18;
    ui->destroyElements();
    delete ui;
    TextRenderer_Release(unk1C);
    delete unk1C;
    delete names;
    unk24->clear();
    delete unk24;
    GameState::exit();
}

INCLUDE_RODATA("src/seg2/paper_state", _vt.10PaperState);

PaperState::~PaperState() {
}

PaperState::PaperState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    prepareSeg3();
}
