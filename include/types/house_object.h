#ifndef HOUSE_OBJECT_H
#define HOUSE_OBJECT_H

#include "common.h"
#include "types/scripted_object.h"

// Object class 6 (OBJCLASS_HOUSE): the subscriber houses. Sets GAMEOBJ_HOUSE when reset and draws without
// the script's checks.
class HouseObject : public ScriptedObject {
  public:
    HouseObject();
    virtual ~HouseObject();
    virtual void release();
    virtual void advance(s32 steps);
    virtual s32 render();
    virtual void reset();
};
SIZE_ASSERT(HouseObject, 0x14C);

#endif
