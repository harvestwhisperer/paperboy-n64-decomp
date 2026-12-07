#ifndef UNK_800BAE30_H
#define UNK_800BAE30_H

#include "common.h"
#include "types/scripted_object.h"

// tu_D03F0's subclass of ScriptedObject that only forwards three virtuals to it (made by
// game_object_manager's makeClass15Object).
class Unk_800BAE30 : public ScriptedObject {
  public:
    Unk_800BAE30();
    virtual ~Unk_800BAE30();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
};

#endif
