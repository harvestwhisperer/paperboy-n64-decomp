#ifndef MATERIAL_ANIM_TRACK_H
#define MATERIAL_ANIM_TRACK_H

#include "common.h"

#include "types/material_key.h"

struct GolModelMaterialTable;
class GolMaterial;

// MaterialAnimTrack::flags bits.
#define MATTRACK_READY 0x1      // the timing is set
#define MATTRACK_PLAYING 0x2
#define MATTRACK_LOOPING 0x4

// A material animation track (material_anim_track): plays keys `first`..`first + count - 1` of a key array
// (MaterialKey: a material and the frame it starts on) over `length` frames at `rate` frames
// per millisecond, setting entry `index` of a model's material table. Flags: 1 = set up,
// 2 = playing, 4 = looping.
class MaterialAnimTrack {
  public:
    /* 0x00 */ GolModelMaterialTable* target;
    /* 0x04 */ u16 index;
    /* 0x06 */ u16 first;
    /* 0x08 */ u16 count;
    /* 0x0A */ u16 length;
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 time;
    /* 0x14 */ u32 flags;

    GolMaterial* getMaterialAt(s32 t, MaterialKey* keys);
    void update(s32 dt, MaterialKey* keys, s32 unused);
    void seekEnd();
    void seekStart();
    void stop();
    void start(GolModelMaterialTable* target, s32 index, s32 loop);
    void clear();
    void copyTiming(MaterialAnimTrack* src);
    void setTiming(s32 first, s32 count, s32 length, s32 fps);
    MaterialAnimTrack();
};
SIZE_ASSERT(MaterialAnimTrack, 0x18);

#endif
