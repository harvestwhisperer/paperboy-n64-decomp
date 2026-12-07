#ifndef UNK_800B9AE0_H
#define UNK_800B9AE0_H

// tu_CA7B0 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/scripted_object.h"

// A script-driven round object (ScriptedObject) with nothing of its own (tu_CA7B0).
class Unk_800B9AE0 : public ScriptedObject {
  public:
    Unk_800B9AE0();
    virtual ~Unk_800B9AE0();
    virtual void release();
    virtual void advance(s32 steps);
    virtual void reset();
};
SIZE_ASSERT(Unk_800B9AE0, 0x14C);

#endif
