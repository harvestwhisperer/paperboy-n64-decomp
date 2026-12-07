#ifndef MOTION_STATE_FACTORY_H
#define MOTION_STATE_FACTORY_H

#include "common.h"

class MotionState;
class ScriptedObject;

// motion_state_factory's behaviour factory, one instance (gMotionStateFactory while it lives): makes the behaviour
// of a kind (0x28..0x44) for an object and deletes it.
class MotionStateFactory {
  public:
    MotionState* create(s32 kind, ScriptedObject* obj);
    void shutdown();
    ~MotionStateFactory();
    MotionStateFactory();
    void destroy(MotionState* behaviour);
    void init();
};

#endif
