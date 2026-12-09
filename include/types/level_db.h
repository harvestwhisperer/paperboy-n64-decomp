#ifndef LEVEL_DB_H
#define LEVEL_DB_H

#include "common.h"
#include "types/object_record.h"

class GameObjectManager;
class ObjectDescDb;

// level_db: the base of the level sections level_table, world_level_db and ui_level_db build from a script
// (Ldb_Read fills its strings): a word, six heap strings, and two pure virtuals.
class LevelDb {
  public:
    /* 0x00 */ ObjectDescDb* unk0; // the object database (gObjectDescDb)
    /* 0x04 */ char* sourceFile;
    /* 0x08 */ char* levelName;
    /* 0x0C */ char* description;
    /* 0x10 */ char* date;
    /* 0x14 */ char* textureFile;
    /* 0x18 */ char* unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ // vtable

    void clearStrings();
    void func_800CAC90(const char* s) asm("func_800CAC90");
    void func_800CACDC(const char* s) asm("func_800CACDC");
    void func_800CAD28(const char* s) asm("func_800CAD28");
    void func_800CAD74(const char* s) asm("func_800CAD74");
    void func_800CADC0(const char* s) asm("func_800CADC0");
    void func_800CAE0C(const char* s) asm("func_800CAE0C");
    ~LevelDb();
    LevelDb();

    virtual void* createObject(ObjectRecord* arg, s32 a2) = 0;
    virtual void* getWorld() = 0;
};
SIZE_ASSERT(LevelDb, 0x48);

#endif
