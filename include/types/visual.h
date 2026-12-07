#ifndef VISUAL_H
#define VISUAL_H

#include "common.h"

class TrackObj;

// The base of seg2's world objects (the world_object family and effect's): the track object it
// drives, then the vtable. Its virtuals do nothing here.
class Visual {
  public:
    /* 0x00 */ TrackObj* obj;
    /* 0x04 */ // vtable

    Visual();
    virtual void init();
    virtual void release();         // releases what vfunc6 made
    virtual s32 update(s32 steps); // advances by `steps` frames
    virtual s32 draw();          // draws
    virtual ~Visual();

    TrackObj* getTrackObj();
};
SIZE_ASSERT(Visual, 0x8);

#endif
