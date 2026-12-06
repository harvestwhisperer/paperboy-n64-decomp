#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

#include "common.h"
#include "types/unk_800B4700.h"
#include "types/vector.h"
#include "types/unk_801113AC.h"

class Unk_800C87D8;
class Unk_800BC8F8;
struct Unk_800C79C0;

// tu_BFF50's class (vtable D_800B8BC8, constructor func_800FA6E0, destructor func_800FA684): the
// world entity the round's objects derive from (tu_C2F00's Unk_800B9300, the player; the items
// of Unk_800B85A8's lists). Stand-in merged from G's and R3's views; tu_BFF50's owner (R1)
// holds the full class.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ Unk_801113AC link;       // its place in the collision grid (tu_B4920)
    /* 0x5C */ Unk_800C87D8** trackObjs; // [0]: the track object it is drawn with
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 pad64[0x68 - 0x64];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ u8 pad6C[0x70 - 0x6C];
    /* 0x70 */ Unk_800C79C0* desc;      // unk64: kind (0x18, 6, 20 tested by tu_B4920; 0xE by the player)
    /* 0x74 */ s32 unk74;
    /* 0x78 */ u8 pad78[0x84 - 0x78];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 pad88[0x8C - 0x88];
    /* 0x8C */ Unk_800B8BC8* unk8C;     // an object it does not collide with
    /* 0x90 */ f32 unk90;
    /* 0x94 */ u32 flags;               // 0x20: has an `.OBB` holder; 0x40: pushed by collisions; 0x80: in the grid
    /* 0x98 */ u16 unk98;
    /* 0x9A */ u8 pad9A[0xD4 - 0x9A];

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23() asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70");
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26(s32 dt) asm("func_800FA5C0");
    virtual s32 vfunc27() asm("func_800FA554");
    virtual void vfunc28() asm("func_800F9F94");
    virtual s32 vfunc29() asm("func_800FA014");
    virtual void vfunc30(Vec3f* dir, Vec3f* up) asm("func_800FA188");
    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_800FA104");
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_800FA040");
    virtual void vfunc33(Vec3f* pos, f32* angle) asm("func_800FA02C");
    virtual void vfunc34(Vec3f* pos, f32 angle) asm("func_800FA024");
    virtual void vfunc35(Vec3f* offset, Vec3f* v, const char* name) asm("func_800F8064");
    virtual void vfunc36() asm("func_800FA880");
    virtual void vfunc37() asm("func_800FA878");
    virtual void vfunc38() asm("func_800FA504");
    virtual void vfunc39() asm("func_800FA484");
    virtual void vfunc40() asm("func_800F9580");
    virtual void vfunc41(s32 arg, f32 value) asm("func_800FA7BC");
    virtual void vfunc42() asm("func_800FA7A8");
    virtual void vfunc43(s32) asm("func_800F9B7C");
    virtual void vfunc44(s32) asm("func_800F9B50");
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual void vfunc47() asm("func_800F9AF0");
    virtual s32 vfunc48(s32 id) asm("func_800F9AC4");
    virtual void vfunc49() asm("func_800F94E0");
    virtual void vfunc50() asm("func_800F94B4");
    virtual void vfunc51() asm("func_800F9A68");
    virtual void vfunc52(s32 id, f32 t) asm("func_800F9A3C");
    virtual void vfunc53(Unk_800B8BC8* other) asm("func_800F9860");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_800F88F8");
    virtual void vfunc55(s32 msg) asm("func_800F9594");
    virtual void vfunc56(f32 speed) asm("func_800F958C");

    s32 func_800F7DC0(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800F7DC0");
    void func_800F8CD4() asm("func_800F8CD4");
    void func_800F92BC(s32 flags) asm("func_800F92BC");
    Unk_800BC8F8* func_800F97B8(const char* name) asm("func_800F97B8");
    s32 func_800F9850() asm("func_800F9850");
    void func_800F9FCC(f32 scale) asm("func_800F9FCC");
    f32 func_800F9FEC() asm("func_800F9FEC");
    f32 func_800FA1C8() asm("func_800FA1C8");
    f32 func_800FA210() asm("func_800FA210");
    f32 func_800FA258() asm("func_800FA258");
    f32 func_800FA2A0() asm("func_800FA2A0");
    f32 func_800FA2E8() asm("func_800FA2E8");
    void func_800FA30C(Vec3f* out) asm("func_800FA30C");
    s32 func_800FA330(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800FA330");
    void func_800FA37C() asm("func_800FA37C");
    void func_800FA3DC() asm("func_800FA3DC");
    void func_800FA4B8() asm("func_800FA4B8");
    void func_800FA530() asm("func_800FA530");
    void func_800FA544() asm("func_800FA544");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD4);

#endif
