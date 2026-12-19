#ifndef LEVEL_DB_H
#define LEVEL_DB_H

#include "common.h"
#include "types/object_record.h"
#include "types/vector.h"

class GameObjectManager;
class ObjectDescDb;

// level_db: the base of the level sections level_table, world_level_db and ui_level_db build from a script
// (Ldb_Read fills its strings): a word, six heap strings, and two pure virtuals.
class LevelDb {
  public:
    /* 0x00 */ ObjectDescDb* objectDescs; // the object database (gObjectDescDb)
    /* 0x04 */ char* sourceFile;
    /* 0x08 */ char* levelName;
    /* 0x0C */ char* description;
    /* 0x10 */ char* date;
    /* 0x14 */ char* textureFile;
    /* 0x18 */ char* unk18;
    /* 0x1C */ Vec3f cameraPos; // where the free camera starts (Ldb_ReadPlacement)
    /* 0x28 */ Vec3f cameraUp;
    /* 0x34 */ Vec3f cameraDir;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ // vtable

    void clearStrings();
    void func_800CAC90(const char* s) asm("func_800CAC90");
    void setTextureFile(const char* s);
    void setDate(const char* s);
    void setDescription(const char* s);
    void setLevelName(const char* s);
    void setSourceFile(const char* s);
    ~LevelDb();
    LevelDb();

    virtual void* createObject(ObjectRecord* arg, s32 a2) = 0;
    virtual void* getWorld() = 0;
};
SIZE_ASSERT(LevelDb, 0x48);

#endif
