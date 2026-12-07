#ifndef STRICT_PATH_MOTION_H
#define STRICT_PATH_MOTION_H

#include "common.h"
#include "types/vector.h"
#include "types/motion_state.h"

class Path;

// strict_path_motion's behaviour (kind 0x2E): moves its object along a path (`path`, the object's
// paths[pathIndex]) at `speed` (key 0x32), `dist` along it, forward or back; at an end a closed
// path wraps and an open one turns round (key 0x3D on each); the object faces 5 units ahead
// and gets the keys 0x3F + flag of the points it passes.
class StrictPathMotion : public MotionState {
  public:
    /* 0x0C */ Path* path;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 forward;
    /* 0x1C */ s32 unk1C; // key 0x3C (0 or not), else obj->unk70->unk8C
    /* 0x20 */ f32 dist;
    /* 0x24 */ Vec3f lastPos;
    /* 0x30 */ u32 lastSeg;
    /* 0x34 */ u32 seg;

    virtual void begin(); // first: the key function
    virtual void update(s32 dt);
    void jumpToNode(u32 index);
    virtual void reverse();
    ~StrictPathMotion();
    StrictPathMotion();
    virtual void reset();
    void setPath(Path* path);
};
SIZE_ASSERT(StrictPathMotion, 0x38);

#endif
