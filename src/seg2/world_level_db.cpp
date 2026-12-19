#include "common.h"
#include "src/seg2/world_level_db.h"
#include "src/seg2/ldb_reader.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "types/game_object_manager.h"
#include "types/scripted_object.h"

WorldLevelDb* gWorldLevelDb = NULL;

WorldLevelDb* WorldLevelDb::getInstance() {
    return gWorldLevelDb;
}

void* WorldLevelDb::getWorld() {
    return objects;
}

void WorldLevelDb::setName(const char* name) {
    Name8_ToBaseName(baseName, name);
}

void WorldLevelDb::getName(char* out) {
    Name8_ToBaseName(out, baseName);
}

WorldLevelDb::WorldLevelDb() {
    objects = NULL;
    gWorldLevelDb = this;
}

WorldLevelDb::~WorldLevelDb() {
    gWorldLevelDb = NULL;
}

void WorldLevelDb::load(const char* path, const char* name) {
    objectDescs = gObjectDescDb;
    objects = gGameObjectManager;
    Ldb_Read(path, this, 0, 1);
}

void WorldLevelDb::clear() {
    LevelDb::clearStrings();
}

void* WorldLevelDb::createObject(ObjectRecord* arg, s32 a2) {
    u8 a = arg->poseAnim;
    u8 b = arg->poseTime;
    ScriptedObject* obj = objects->makeObject(arg, a2);
    if ((obj->flags >> 5) & 1) {
        obj->setPose(a, b);
    }
    return obj;
}
