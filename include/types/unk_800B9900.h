#ifndef UNK_800B9900_H
#define UNK_800B9900_H

#include "common.h"
#include "types/scripted_object.h"

// A script-driven round object (ScriptedObject) with nothing of its own (tu_CA700).
class Unk_800B9900 : public ScriptedObject {
  public:
    Unk_800B9900();
    virtual ~Unk_800B9900();
    virtual void release();
    virtual void advance(s32 steps);
    virtual void reset();
};
SIZE_ASSERT(Unk_800B9900, 0x14C);

#endif
