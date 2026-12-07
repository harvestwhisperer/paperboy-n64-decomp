#ifndef PULSING_OBJECT_H
#define PULSING_OBJECT_H

// pulsing_object holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/scripted_object.h"

// A script-driven round object (ScriptedObject) that pulses its model (pulsing_object): its scale
// follows a product of two cosines of the frame count; with a description of kind 9 it
// stays at a fixed place (gChaseCamera) instead.
class PulsingObject : public ScriptedObject {
  public:
    /* 0x14C */ f32 pulse;

    PulsingObject();
    virtual ~PulsingObject();
    virtual void release();
    virtual void advance(s32 steps);
    virtual s32 render();
    virtual void reset();
};
SIZE_ASSERT(PulsingObject, 0x150);

#endif
