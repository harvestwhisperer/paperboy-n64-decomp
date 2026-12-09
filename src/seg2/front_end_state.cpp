#include "common.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "types/front_end_state.h"
#include "types/level_table.h"
#include "types/ui_level_db.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/ui_command_registry.h"
#include "types/screen_table.h"
#include "types/text_renderer.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/front_end_state.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/screen_table.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg2/front_end_state", D_800B1D70);

// Starts the front end: black background, the UI, "UI.LDB" (".LDF" from the development
// build's files), then the screen GameSubContext::unk178 names.
#ifdef NON_MATCHING
void FrontEndState::enter() {  // differs: levelName's address kept in a saved register; ldb reloaded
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
    GameSubContext* sub = &gGameContextPtr->unk54;
    Name8_ToBaseName(levelName, gLevelTable->levels[sub->levelIndex]->name);
    Name8_ToString(name, levelName);
    gUiManager->unkB4 = 0;
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    ldb->load("UI", gGameContextPtr->unk10 ? "UI.LDB" : "UI.LDF");
    char dbName[8];
    Name8_Copy(dbName, "UI");
    Name8_ToBaseName(ldb->name, dbName);
    gInputRouter->setDeadZone(2.0f);
    ui->useFrontEndActions();
    ui->startObjects();
    unk24 = new ScreenTable;
    unk24->init();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 1, 3);
    gRoundClock->setPaused(1);
    switch (sub->unk178) {
        case 2:
        case 3:
            gRouteMap->applyLevelPlacement();
            gRouteMap->loadNeighborhoodMap();
            ui->showScreen("SBTY");
            break;
        case 6:
            ui->showScreen("LIC0");
            break;
        case 1:
            ui->showScreen("TOP");
            UiCmd_PlayMainUiMusic(0);
            break;
        case 7:
            ui->showScreen("GMWM");
            UiCmd_PlayMainUiMusic(0);
            break;
        case 5:
            ui->showScreen("LV1");
            ui->moveFocus((UiElement*)gObjectNameTable->find(gGameSubContext->unk110));
            UiCmd_PlayMainUiMusic(0);
            break;
        case 4:
            ui->showScreen("CRED");
            break;
#if defined(VERSION_PAL)
        case 8:
#endif
        default:
            gPakSaveMenu->checkPakForMenu();
            break;
    }
    ui->saveCamera();
    if (gGameSubContext->unk5D8 == 0) {
        UiCmd_ShowControls(sub->unk130);
        sub->unk5D8 = 1;
    } else {
        UiCmd_ShowControls(sub->unk130);
    }
    UiCmd_ResetAttract(0);
    sub->updateUnlockedLevels();
}
#else
INCLUDE_ASM("src/seg2/front_end_state", enter__13FrontEndState);
#endif

void FrontEndState::draw() {
}

void FrontEndState::update(s32 dt) {
    GameState::update(dt);
}

void FrontEndState::exit() {
    gInputRouter->setDeadZone(1.0f);
    ldb->clear();
    delete ldb;
    delete unk18;
    unk24->release();
    delete unk24;
    ui->destroyElements();
    delete ui;
    TextRenderer_Release(unk1C);
    delete unk1C;
    delete names;
    GameState::exit();
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/front_end_state", _vt.13FrontEndState);

FrontEndState::~FrontEndState() {
}

FrontEndState::FrontEndState() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    prepareSeg3();
}
