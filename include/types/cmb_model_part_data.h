#ifndef CMB_MODEL_PART_DATA_H
#define CMB_MODEL_PART_DATA_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;

class CmbModelPartData {
  public:
    /* 0x00 */ f32 speed;     // key frames per millisecond
    /* 0x04 */ Vec3f vel;     // the entity's velocity while the animation plays
    /* 0x10 */ Sphere bounds; // the bounding sphere
    /* 0x20 */ s32 trackBase;
    /* 0x24 */ u16 frames;
    /* 0x26 */ u16 loopFrames;
    /* 0x28 */ f32 pos[3];

    CmbModelPartData();

    void read(GolFileParser* parser);
    void setPos(f32* src);
    void getPos(f32* dst);
    f32 wrapValue(f32 value);
};

#endif
