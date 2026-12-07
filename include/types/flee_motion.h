#ifndef FLEE_MOTION_H
#define FLEE_MOTION_H

#include "common.h"
#include "types/chase_motion.h"

// flee_motion's ChaseMotion of kind 0x31: steers away from its target (no virtuals of its own: it
// stores its base's vtable).
class FleeMotion : public ChaseMotion {
  public:
    ~FleeMotion();
    FleeMotion();
};

#endif
