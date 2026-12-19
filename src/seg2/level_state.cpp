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
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_session.h"
#include "src/seg2/level_state.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/game_object.h"
#include "src/seg2/text_renderer.h"

// The level's name, as its files have it.
static inline void getLevelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

// Names the screen the front end opens next.
static inline void setScreen(GameSubContext* sub, const char* name) {
    strcpy(sub->levelSignName, name);
}

static inline TrackObjManager* trackObjs() {
    return gTrackObjManager;
}

s32 LevelState::usesSeg3() {
    return 0;
}

s32 LevelState::loadsLevelData() {
    return 1;
}

s32 LevelState::isInGame() {
    return 1;
}

LevelState::LevelState() {
    ui = NULL;
    ldb = NULL;
    commands = NULL;
    text = NULL;
    names = NULL;
    tutorial = NULL;
    prepareSeg3();
}

LevelState::~LevelState() {
}

// Starts a level: the UI, "MT.LDB" (".LDF" from the development build's files), the level's
// background colour.
void LevelState::enter() {
    char levelName[8];
    char name[16];

    GameState::enter();
    names = new ObjectNameTable;
    ui = new UiManager;
    ui->setup();
    GameContext* game = gGameContextPtr;
    LevelTable* table = gLevelTable;
    GameSubContext* sub = &game->subContext;
    LevelInfo* level = table->levels[sub->levelIndex];
    getLevelName(level, levelName);
    Name8_ToString(name, levelName);
    strcpy(game->subContext.levelName, name);
    gInputRouter->setDeadZone(1.0f);
    commands = new UiCommandRegistry;
    commands->clearCommandCount();
    ldb = new UiLevelDb;
    if (gGameContextPtr->binaryFiles) {
        ldb->load("UI", "MT.LDB");
    } else {
        ldb->load("UI", "MT.LDF");
    }
    char dbName[8];
    Name8_Copy(dbName, "MT");
    Name8_ToBaseName(ldb->dbName, dbName);
    ui->useLevelActions();
    ui->startObjects();
    text = new TextRenderer;
    text->init(0, 1);
    ui->setTimeValue(0);
    gHeadlineDb->queuedEvent = 0;
    if (sub->resetLevelSign != 0) {
        setScreen(sub, "LV1");
        sub->resetLevelSign = 0;
    }
    RouteMap* map = gRouteMap;
    s32 kind = level->kind;
    s32 index = sub->levelIndex;
    if (kind == 2 || kind == 4) {
        map->collectMarkers(kind);
    } else if (index == 0x18) {
        map->placeHersHouse(kind);
    }
    ui->introRunning = 1;
    gRouteMap->loadLevelMap();
    if (sub->playingDemo == 0 && sub->recordingDemo == 0 && index == 0) {
        tutorial = new Tutorial;
        tutorial->start(0);
    }
    sub->levelInfo = level;
    gObjectNameTable->find("BG")->setVertexColors(&level->bgColor1, 4);
    trackObjs()->setClearColor(*(ColorRGBA*)&level->bgColor1);
    table->beginRoundSummary();
    sub->levelAbandoned = 0;
    gGameSession->unk88 = 1;
}

void LevelState::update(s32 dt) {
    GameState::update(dt);
    if (tutorial != NULL) {
        tutorial->update(dt);
    }
}

void LevelState::draw() {
}

void LevelState::exit() {
    gInputRouter->setDeadZone(1.0f);
    if (gGameSubContext->levelAbandoned == 0) {
        LevelTable* table = gLevelTable;
        table->storeResults();
        table->enterHighScore(table->score + table->getExtraScore());
        table->storeGoalMet();
        table->endRoundSummary();
    }
    if (tutorial != NULL) {
        tutorial->release();
        delete tutorial;
    }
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
