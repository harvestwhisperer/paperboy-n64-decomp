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

void* WorldLevelDb::createObject(ObjectRecord* arg, s32 a2) {
    u8 a = arg->poseAnim;
    u8 b = arg->poseTime;
    ScriptedObject* obj = unk48->makeObject(arg, a2);
    if ((obj->flags >> 5) & 1) {
        obj->setPose(a, b);
    }
    return obj;
}

void WorldLevelDb::clear() {
    LevelDb::clearStrings();
}

void WorldLevelDb::load(const char* path, const char* name) {
    unk0 = gObjectDescDb;
    unk48 = gGameObjectManager;
    Ldb_Read(path, this, 0, 1);
}

WorldLevelDb::~WorldLevelDb() {
    gWorldLevelDb = NULL;
}

WorldLevelDb::WorldLevelDb() {
    unk48 = NULL;
    gWorldLevelDb = this;
}

void WorldLevelDb::getName(char* out) {
    Name8_ToBaseName(out, unk6C);
}

void WorldLevelDb::setName(const char* name) {
    Name8_ToBaseName(unk6C, name);
}

void* WorldLevelDb::getWorld() {
    return unk48;
}

WorldLevelDb* WorldLevelDb::getInstance() {
    return gWorldLevelDb;
}

