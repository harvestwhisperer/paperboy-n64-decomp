#ifndef UNK_80134CFC_H
#define UNK_80134CFC_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_8012480C.h"

class Unk_80135CAC;
class Unk_80003278;
class GolRenderDevice;
struct Unk_80134D5C;

// A particle emitter (tu_FCA00; no vtable, named after its constructor): runs an emitter
// description (Unk_80135CAC) on its particle system, spawning particles at `pos` with the
// description's spawn velocities turned by `basis` plus `vel`. The `.emb` set (tu_FD0A0)
// owns an array of them and hands them out through its slots.
class Unk_80134CFC {
  public:
    /* 0x000 */ Unk_80135CAC* desc;
    /* 0x004 */ Unk_80134D5C* slot;  // the slot that holds this emitter
    /* 0x008 */ Unk_8012480C particles;
    /* 0x144 */ Vec3f vel;
    /* 0x150 */ Vec3f pos;
    /* 0x15C */ Mat3f basis;         // rows: forward, side, up
    /* 0x180 */ u32 timer;           // ms since the last spawn
    /* 0x184 */ u32 age;             // ms since the start

    void func_801346D0(Vec3f* forward, Vec3f* up) asm("func_801346D0");
    void func_80134834(Unk_80135CAC* desc) asm("func_80134834");
    void func_80134910(s32 dt) asm("func_80134910");
    void func_80134AD0(GolRenderDevice* dev) asm("func_80134AD0");
    void func_80134AEC(GolRenderDevice* dev) asm("func_80134AEC");
    void func_80134AF4() asm("func_80134AF4");
    void func_80134B24() asm("func_80134B24");
    void func_80134B54(Vec3f* v) asm("func_80134B54");
    void func_80134B88(Vec3f* out) asm("func_80134B88");
    void func_80134BA4(Vec3f* p) asm("func_80134BA4");
    void func_80134BC0(Mat3f* out) asm("func_80134BC0");
    void func_80134C0C(Unk_80003278* platform, GolRenderDevice* dev) asm("func_80134C0C");
    void func_80134C34() asm("func_80134C34");
    void func_80134C90() asm("func_80134C90");
    ~Unk_80134CFC();  // func_80134CAC
    Unk_80134CFC() asm("func_80134CFC");
};
SIZE_ASSERT(Unk_80134CFC, 0x188);

// A slot of the `.emb` set (tu_FD0A0) that an emitter is handed out through (constructor and
// destructor in tu_FCA00, named after the constructor).
struct Unk_80134D5C {
    /* 0x0 */ Unk_80134CFC* emitter;
    /* 0x4 */ u8 flags;  // 1: in use

    ~Unk_80134D5C();  // func_80134D30
    Unk_80134D5C() asm("func_80134D5C");
};
SIZE_ASSERT(Unk_80134D5C, 0x8);

#endif
