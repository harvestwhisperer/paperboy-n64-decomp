#ifndef UNK_80135CAC_H
#define UNK_80135CAC_H

#include "common.h"
#include "types/vector.h"

struct GolFileParser;
class GolRenderDevice;
class GolMaterial;
struct GolNameTable;
class Unk_8012D0D0;

// An entry of the frame array of an Unk_8012D0D0 (its word at 0x8; 0x18 bytes, read only by
// the particle system).
struct Unk_80135CAC_Frame {
    /* 0x00 */ u8 pad0[0x18];
};

// A named particle-emitter description of an `.emb` file (tu_FDB30; no vtable, named after its
// constructor): spawn points, rate, chance and the particles' size, growth, lifetime and look.
// Unk_80134CFC emitters (tu_FCA00) run it.
class Unk_80135CAC {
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
    /* 0x38 */ Unk_80135CAC_Frame* frame;  // token 0x2E
    /* 0x3C */ Unk_8012D0D0* maf;          // its words 0x0 and 0x4 go to the particle system
    /* 0x40 */ GolMaterial* material;      // token 0x34

    void func_80135800(Unk_8012D0D0* maf, GolRenderDevice* dev, GolFileParser* parser,
                       GolNameTable* names) asm("func_80135800");
    void func_80135B74(Vec3f* out) asm("func_80135B74");
    void func_80135B90(Vec3f* out, u32 index) asm("func_80135B90");
    void func_80135BD0() asm("func_80135BD0");
    void func_80135C28() asm("func_80135C28");
    Unk_80135CAC_Frame* getFrame() { return frame; }
    Unk_8012D0D0* getMaf() { return maf; }
    GolMaterial* getMaterial() { return material; }
    f32 getWidth() { return width; }
    f32 getHeight() { return height; }
    f32 getWidthGrowth() { return widthGrowth; }
    f32 getHeightGrowth() { return heightGrowth; }
    f32 getRadius() { return radius; }
    s32 getInterval() { return interval; }

    ~Unk_80135CAC();  // func_80135C68
    Unk_80135CAC() asm("func_80135CAC");
};
SIZE_ASSERT(Unk_80135CAC, 0x44);

#endif
