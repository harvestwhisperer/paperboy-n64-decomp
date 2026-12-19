#ifndef WORLD_LEVEL_DB_H
#define WORLD_LEVEL_DB_H

#include "common.h"
#include "types/level_db.h"

// world_level_db: a level section (LevelDb) built by paper_state's state from a script; its one
// instance is D_801274C0. unk48 is gGameObjectManager (player) when loaded.
class WorldLevelDb : public LevelDb {
  public:
    /* 0x48 */ GameObjectManager* unk48;
    /* 0x4C */ u8 pad4C[0x20];
    /* 0x6C */ char unk6C[8];

    virtual void* createObject(ObjectRecord* arg, s32 a2);
    void clear();
    void load(const char* path, const char* name); // name: unused
    ~WorldLevelDb();
    WorldLevelDb();
    void getName(char* out);
    void setName(const char* name);
    virtual void* getWorld();
    static WorldLevelDb* getInstance();
};
SIZE_ASSERT(WorldLevelDb, 0x74);

#endif
