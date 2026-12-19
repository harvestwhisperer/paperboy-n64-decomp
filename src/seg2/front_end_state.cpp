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

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

FrontEndState::FrontEndState() {
    ui = NULL;
    ldb = NULL;
    commands = NULL;
    text = NULL;
    names = NULL;
    screens = NULL;
    prepareSeg3();
}

FrontEndState::~FrontEndState() {
}

// Starts the front end: black background, the UI, "UI.LDB" (".LDF" from the development
// build's files), then the screen GameSubContext::frontEndScreen names.
void FrontEndState::enter() {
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
    GameSubContext* sub = &gGameContextPtr->subContext;
    getLevelName(gLevelTable->levels[sub->levelIndex], levelName);
    Name8_ToString(name, levelName);
    gUiManager->paused = 0;
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    if (gGameContextPtr->binaryFiles) {
        ldb->load("UI", "UI.LDB");
    } else {
        ldb->load("UI", "UI.LDF");
    }
    char dbName[8];
    Name8_Copy(dbName, "UI");
    Name8_ToBaseName(ldb->dbName, dbName);
    gInputRouter->setDeadZone(2.0f);
    ui->useFrontEndActions();
    ui->startObjects();
    screens = new ScreenTable;
    screens->init();
    text = new TextRenderer;
    text->init(1, 3);
    gRoundClock->setPaused(1);
    switch (sub->frontEndScreen) {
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
            ui->moveFocus((UiElement*)gObjectNameTable->find(gGameSubContext->levelSignName));
            UiCmd_PlayMainUiMusic(0);
            break;
        case 2:
            gRouteMap->applyLevelPlacement();
            gRouteMap->loadNeighborhoodMap();
            ui->showScreen("SBTY");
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
    if (gGameSubContext->controlsShown == 0) {
        UiCmd_ShowControls(sub->buttonLayout);
        sub->controlsShown = 1;
    } else {
        UiCmd_ShowControls(sub->buttonLayout);
    }
    UiCmd_ResetAttract(0);
    sub->updateUnlockedLevels();
}

void FrontEndState::exit() {
    gInputRouter->setDeadZone(1.0f);
    ldb->clear();
    delete ldb;
    delete commands;
    screens->release();
    delete screens;
    ui->destroyElements();
    delete ui;
    text->release();
    delete text;
    delete names;
    GameState::exit();
}

void FrontEndState::update(s32 dt) {
    GameState::update(dt);
}

void FrontEndState::draw() {
}
