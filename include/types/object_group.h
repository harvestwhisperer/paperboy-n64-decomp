#ifndef OBJECT_GROUP_H
#define OBJECT_GROUP_H

#include "common.h"

class GameObject;
class Region;
struct DispatchMessage;

// object_record: a group of game objects: `objects` named one by one, then every instance of the
// descriptions `descs` (indices into the object database gObjectDescDb; an instance count at
// 0x95 and a list of instances through GameObject::next at 0xA8 of each description).
// ObjectGroup_BuildAll builds the groups from named data blocks.
class ObjectGroup {
  public:
    /* 0x0 */ s32* descs;
    /* 0x4 */ GameObject** objects;
    /* 0x8 */ u32 numDescs;
    /* 0xC */ u32 numObjects;

    s32 anyInSphere(Region* sphere);
    void runScriptKey(s32 arg, GameObject* parent);
    void sendMessage(DispatchMessage msg, GameObject* parent);
    s32 contains(GameObject* obj);
    void release();
    void setup(u32 numObjects, u32 numDescs);
    // In-class: inlined where groups are made and freed (ObjectGroup_BuildAll, ObjectGroup_FreeAll); the
    // ROM's out-of-line copies are __11ObjectGroup and func_800F0CD4.
    ObjectGroup() : descs(NULL), objects(NULL), numDescs(0), numObjects(0) {
    }
    ~ObjectGroup() {
    }
};
SIZE_ASSERT(ObjectGroup, 0x10);

#endif
