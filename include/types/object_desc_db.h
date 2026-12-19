#ifndef OBJECT_DESC_DB_H
#define OBJECT_DESC_DB_H

#include "common.h"

struct ObjectDesc;
class GameObject;

// The object descriptions of the game (the `.OCB` files, read by Ocb_Read in ocb_reader),
// by name; its one instance is gObjectDescDb (GameSession::unk3C). object_desc_db.
class ObjectDescDb {
  public:
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 capacity;      // grows by 20
    /* 0x8 */ ObjectDesc** descs;

    ObjectDesc* add();
    void func_800F4D48() asm("func_800F4D48");
    void remove(ObjectDesc* desc);
    GameObject* findObject(const char* name, s32 key) asm("findObject__12ObjectDescDbPCcSc");
    GameObject* getObject(const char* name, s32 n);
    s32 getKind(const char* name);
    s32 contains(const char* name);
    u32 indexOf(const char* name);
    ObjectDesc* getNth(s32 n);
    ObjectDesc* getAt(s32 i);
    ObjectDesc* find(const char* name);
    ObjectDesc* findByClass(s32 unk64);
    void removeAll();
    void load(const char* name, s32 arg);
    void loadFromDir(const char* dir, const char* name, s32 arg);
    ~ObjectDescDb();
    ObjectDescDb();
};
SIZE_ASSERT(ObjectDescDb, 0xC);

#endif
