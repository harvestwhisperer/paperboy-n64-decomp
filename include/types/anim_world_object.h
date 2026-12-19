#ifndef ANIM_WORLD_OBJECT_H
#define ANIM_WORLD_OBJECT_H

#include "common.h"
#include "types/world_object.h"

struct OdbFile;
struct TokenList;

// A world object of up to two animated track objects (one per part name of its variant; a
// part named like an earlier one is skipped), each with an optional object database.
class AnimWorldObject : public WorldObject {
  public:
    /* 0x18 */ TokenList* data;    // the shown part's database's table (OdbFile::animStates)
    /* 0x1C */ TokenList* datas[2];
    /* 0x24 */ OdbFile* odbs[2]; // `.ODB` databases from gGameObjectManager->getOdb

    AnimWorldObject();
    void release();
    s32 update(s32 steps); // 1 when the animation has ended, 2 when ...
    s32 draw();
    ~AnimWorldObject();
    s32 load(ObjectDesc* desc, u8 variant, s32 binary);
    s32 isAnimated();
    void showPart(s32 index);
    virtual s32 isPlayer();

    TokenList* getPartData();
};
SIZE_ASSERT(AnimWorldObject, 0x2C);

#endif
