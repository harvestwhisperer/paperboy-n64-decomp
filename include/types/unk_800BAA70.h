#ifndef UNK_800BAA70_H
#define UNK_800BAA70_H

#include "common.h"
#include "types/scripted_object.h"

// tu_D01A0's subclass of ScriptedObject that only forwards three virtuals to it (made by
// game_object_manager's makeClass13Object).
class Unk_800BAA70 : public ScriptedObject {
  public:
    Unk_800BAA70();
    virtual ~Unk_800BAA70();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
};

#endif
