#ifndef EMITTER_DESC_H
#define EMITTER_DESC_H

#include "common.h"
#include "types/vector.h"

struct GolFileParser;
class GolRenderDevice;
class GolMaterial;
struct GolNameTable;
class MaterialAnim;
class MaterialAnimTrack;

// A named particle-emitter description of an `.emb` file (emitter_desc; no vtable, named after its
// constructor): spawn points, rate, chance and the particles' size, growth, lifetime and look.
// ParticleEmitter emitters (particle_emitter) run it.
class EmitterDesc {
  public:
    /* 0x00 */ Vec3f* points;        // spawn velocities (token 0x2B)
    /* 0x04 */ u32 pointCount;
    /* 0x08 */ Vec3f accel;          // token 0x2A
    /* 0x14 */ s32 interval;         // ms between spawns (token 0x28: per second)
    /* 0x18 */ u8 chance;            // a spawn happens when a random byte is at least this (0x29)
    /* 0x19 */ u8 priority;          // token 0x35
    /* 0x1C */ f32 width;            // token 0x2C
    /* 0x20 */ f32 height;           // token 0x2D
    /* 0x24 */ f32 widthGrowth;      // token 0x31
    /* 0x28 */ f32 heightGrowth;     // token 0x32
    /* 0x2C */ f32 radius;           // token 0x33
    /* 0x30 */ s32 lifetime;         // a particle's (token 0x2F)
    /* 0x34 */ s32 duration;         // the emitter's, -1: forever (token 0x30)
    /* 0x38 */ MaterialAnimTrack* frame;        // token 0x2E: one of `maf`'s tracks
    /* 0x3C */ MaterialAnim* maf;          // its keys go to the particle system
    /* 0x40 */ GolMaterial* material;      // token 0x34

    void parse(MaterialAnim* maf, GolRenderDevice* dev, GolFileParser* parser,
                       GolNameTable* names);
    void getAccel(Vec3f* out);
    void getSpawnVelocity(Vec3f* out, u32 index);
    void reset();
    void release();
    MaterialAnimTrack* getFrame() { return frame; }
    MaterialAnim* getMaf() { return maf; }
    GolMaterial* getMaterial() { return material; }
    f32 getWidth() { return width; }
    f32 getHeight() { return height; }
    f32 getWidthGrowth() { return widthGrowth; }
    f32 getHeightGrowth() { return heightGrowth; }
    f32 getRadius() { return radius; }
    u32 getPointCount() { return pointCount; }
    s32 getInterval() { return interval; }

    ~EmitterDesc();  // func_80135C68
    EmitterDesc();
};
SIZE_ASSERT(EmitterDesc, 0x44);

#endif
