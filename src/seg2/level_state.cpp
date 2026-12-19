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
    strcpy(sub->unk110, name);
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
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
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
    GameSubContext* sub = &game->unk54;
    LevelInfo* level = table->levels[sub->levelIndex];
    getLevelName(level, levelName);
    Name8_ToString(name, levelName);
    strcpy(game->unk54.unk17C, name);
    gInputRouter->setDeadZone(1.0f);
    unk18 = new UiCommandRegistry;
    unk18->clearFlag();
    ldb = new UiLevelDb;
    if (gGameContextPtr->unk10) {
        ldb->load("UI", "MT.LDB");
    } else {
        ldb->load("UI", "MT.LDF");
    }
    char dbName[8];
    Name8_Copy(dbName, "MT");
    Name8_ToBaseName(ldb->unk6C, dbName);
    ui->useLevelActions();
    ui->startObjects();
    unk1C = new TextRenderer;
    TextRenderer_Init(unk1C, 0, 1);
    ui->setTimeValue(0);
    gHeadlineDb->unk84 = 0;
    if (sub->unk12C != 0) {
        setScreen(sub, "LV1");
        sub->unk12C = 0;
    }
    RouteMap* map = gRouteMap;
    s32 kind = level->kind;
    s32 index = sub->levelIndex;
    if (kind == 2 || kind == 4) {
        map->collectMarkers(kind);
    } else if (index == 0x18) {
        map->placeHersHouse(kind);
    }
    ui->unk74 = 1;
    gRouteMap->loadLevelMap();
    if (sub->unk168 == 0 && sub->unk164 == 0 && index == 0) {
        unk24 = new Tutorial;
        unk24->start(0);
    }
    sub->unk5DC = (u32)level;
    gObjectNameTable->find("BG")->setVertexColors(&level->bgColor1, 4);
    trackObjs()->setClearColor(*(ColorRGBA*)&level->bgColor1);
    table->beginRoundSummary();
    sub->unk5F0 = 0;
    gGameSession->unk88 = 1;
}

void LevelState::update(s32 dt) {
    GameState::update(dt);
    if (unk24 != NULL) {
        unk24->update(dt);
    }
}

void LevelState::draw() {
}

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
