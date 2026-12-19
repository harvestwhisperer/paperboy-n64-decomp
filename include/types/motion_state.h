#ifndef MOTION_STATE_H
#define MOTION_STATE_H

#include "common.h"

class ScriptedObject;

// setParam's parameter, which each behaviour reads its own way (passed in a register).
union MotionState_Arg {
    void* p;
    f32 f;
    s32 i;
};

// The base of the behaviours motion_state_factory's factory makes (aiming_motion .. homing_motion): a kind (`kind`,
// 0x27 here), the object it drives (`obj`), then the vtable. Its virtuals do nothing; the
// destructor is not virtual (the factory deletes through this class).
class MotionState {
  public:
    /* 0x0 */ s32 kind;
    /* 0x4 */ ScriptedObject* obj;
    /* 0x8 */ // vtable

    ~MotionState();
    MotionState();
    virtual void init(s32 kind, ScriptedObject* obj); // sets both
    virtual void setParam(MotionState_Arg arg);
    virtual void begin();                // starts
    virtual void update(s32 dt);          // updates (dt in ms)
    virtual void reverse();
    virtual void reset();

    void stop();
    s32 getKind();
};
SIZE_ASSERT(MotionState, 0xC);

#endif
