#ifndef OBJECT_GROUP_ITER_H
#define OBJECT_GROUP_ITER_H

#include "common.h"
#include "types/object_group.h"

class GameObject;

// object_record: walks a group's objects, then the instances of its descriptions.
class ObjectGroupIter {
  public:
    /* 0x00 */ ObjectGroup* group;
    /* 0x04 */ u32 objectIndex;
    /* 0x08 */ u32 descIndex;
    /* 0x0C */ u32 base;       // instances of the descriptions before descIndex
    /* 0x10 */ u32 count;      // instances of description descIndex
    /* 0x14 */ u32 total;      // objects plus instances
    /* 0x18 */ GameObject* cur;

    GameObject* getAt(u32 index);
    GameObject* next();
    GameObject* nextInWorld();
    void start(ObjectGroup* group);
    // Empty; other TUs call them (__15ObjectGroupIter, _._15ObjectGroupIter), object_record inlines them.
    ObjectGroupIter();
    ~ObjectGroupIter();
};
SIZE_ASSERT(ObjectGroupIter, 0x1C);

#endif
