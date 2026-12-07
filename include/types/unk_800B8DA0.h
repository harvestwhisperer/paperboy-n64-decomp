#ifndef UNK_800B8DA0_H
#define UNK_800B8DA0_H

#include "common.h"
#include "types/scripted_object.h"

// tu_C2E50: a subclass of scripted_object's game object that adds nothing: its three overrides only
// call the base's (vfunc24 release, vfunc26 advance, vfunc57).
class Unk_800B8DA0 : public ScriptedObject {
  public:
    virtual ~Unk_800B8DA0();
    Unk_800B8DA0();
    void release();
    void advance(s32 steps);
    void reset();
};

#endif
