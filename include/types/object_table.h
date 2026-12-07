#ifndef OBJECT_TABLE_H
#define OBJECT_TABLE_H

#include "common.h"
#include "types/vector.h"
#include "types/long_name_table.h"

class GameObject;
class WorldObjectFactory;

// object_table: a name table (LongNameTable) that also keeps a growing array of game objects and
// runs per-object virtuals over it. Base of the UI hub's screen object (UiManager, ui_manager)
// and of game_object_manager's object manager (GameObjectManager).
class ObjectTable : public LongNameTable {
  public:
    /* 0x0C */ GameObject** items;
    /* 0x10 */ u32 capacity;
    /* 0x14 */ u32 count;
    /* 0x18 */ WorldObjectFactory* unk18; // the world-object factory (gWorldObjectFactory)
    /* 0x1C */ void* unk1C;         // gCameraRig

    ObjectTable();
    virtual ~ObjectTable();
    virtual void update(s32 arg) = 0;
    virtual void draw();
    virtual void startObjects();

    void growItems();
    void func_800EB57C() asm("func_800EB57C");
    void func_800EB5F0() asm("func_800EB5F0");
    GameObject* getItem(u32 i);
    u32 getCount();
    void clearItems();
    void endSlowMotion();
    void slowAll(s32 arg);
    s32 touchesPlayer(Vec3f* pos, f32 radius);
    void func_800EB834() asm("func_800EB834");
    void bindWorld();
};
SIZE_ASSERT(ObjectTable, 0x20);

#endif
