#ifndef UNK_800B9720_H
#define UNK_800B9720_H

// tu_CA5E0 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/scripted_object.h"

// A script-driven round object (ScriptedObject) that sets flag 0x400 when reset (tu_CA5E0).
class Unk_800B9720 : public ScriptedObject {
  public:
    Unk_800B9720();
    virtual ~Unk_800B9720();
    virtual void release();
    virtual void advance(s32 steps);
    virtual s32 render();
    virtual void reset();
};
SIZE_ASSERT(Unk_800B9720, 0x14C);

#endif
