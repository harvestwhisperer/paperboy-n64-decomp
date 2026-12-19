#include "common.h"
#include "src/seg2/ui_level_db.h"
#include "src/seg2/ldb_reader.h"
#include "src/seg2/game_state.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/level_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "types/game_state.h"

UiLevelDb* gUiLevelDb = NULL;

// Loads `<TYPE>.LDB` for the level's HUD database type (getHudType), if it has one.
void UiLevelDb::loadHudDb() {
    char path[64];
    u32 type = gLevelTable->getHudType(gGameSubContext->levelIndex);
    s32 found = TRUE;
    switch (type) {
        case 1:
            strcpy(path, "ALIEN");
            break;
        case 2:
            strcpy(path, "BRAIN");
            break;
        case 3:
            strcpy(path, "DYNAMITE");
            break;
        case 4:
            strcpy(path, "FLAG");
            break;
        case 5:
            strcpy(path, "FIRE");
            break;
        case 6:
            strcpy(path, "ZOMBIE");
            break;
        case 7:
            strcpy(path, "FROG");
            break;
        case 9:
            strcpy(path, "MBOX");
            break;
        case 10:
            strcpy(path, "ANIMAL");
            break;
        case 0:
        default:
            found = FALSE;
            break;
    }
    if (found) {
        strcat(path, ".LDB");
        Ldb_Read(path, this, 1, 0);
    }
}

UiLevelDb* UiLevelDb::getInstance() {
    return gUiLevelDb;
}

void* UiLevelDb::getWorld() {
    return uiManager;
}

void UiLevelDb::setName(const char* name) {
    Name8_ToBaseName(dbName, name);
}

void UiLevelDb::getName(char* out) {
    Name8_ToBaseName(out, dbName);
}

UiLevelDb::UiLevelDb() {
    uiManager = NULL;
    gUiLevelDb = this;
}

UiLevelDb::~UiLevelDb() {
    gUiLevelDb = NULL;
}

static inline DirectoryStack* UiLevelDb_cwd() {
    return gDirectoryStack;
}

// Loads the section from path in directory dir, then the hazard's own script.
void UiLevelDb::load(const char* dir, const char* path) {
    DirectoryStack* cwd = UiLevelDb_cwd();
    GameState* game;
    cwd->push(dir);
    strcpy(dirName, dir);
    objectDescs = gObjectDescDb;
    uiManager = gUiManager;
    game = gGameState;
    Ldb_Read(path, this, game->isInGame(), 0);
    if (game->isInGame()) {
        loadHudDb();
    }
    cwd->pop();
}

void UiLevelDb::clear() {
    LevelDb::clearStrings();
    uiManager = NULL;
}

void* UiLevelDb::createObject(ObjectRecord* arg, s32 a2) {
    return uiManager->buildElements(arg, a2);
}
