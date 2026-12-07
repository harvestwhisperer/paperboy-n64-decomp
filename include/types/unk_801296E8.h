#ifndef UNK_801296E8_H
#define UNK_801296E8_H

// The vtable stays asm (INCLUDE_RODATA in tu_F5430) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/vector.h"

class GolFileParser;
class Unk_8012D950;
struct GolWorldEntity;
struct GolModelEntity;

// The base of seg3's scene elements (tu_F5430, vtable D_801296E8): the cinema player
// (tu_F5C80) creates them from its `.ceb` file and drives them through the movie's events.
// Each element is attached to up to three world objects, looked up by name while parsing
// (func_8012D100) or handed over by an event (vfunc4..vfunc6).
class Unk_801296E8 {
  public:
    /* 0x00 */ GolWorldEntity* entity;  // any model (vfunc4)
    /* 0x04 */ GolWorldEntity* unk4;    // a model or bsp model (vfunc5)
    /* 0x08 */ GolModelEntity* jointed; // a jointed model (vfunc6)
    /* 0x0C */ s32 started;
    /* 0x10 */ // vtable

    Unk_801296E8();                                                     // func_8012D5E8
    virtual ~Unk_801296E8();                                            // func_8012D5B8
    virtual void vfunc2() asm("func_8012D59C");                         // start
    virtual void vfunc3(Vec3f* pos, Vec3f* a, Vec3f* b) asm("func_8012D564");  // place
    virtual void vfunc4(GolWorldEntity* entity) asm("func_8012D52C");
    virtual void vfunc5(GolWorldEntity* entity) asm("func_8012D4F4");
    virtual void vfunc6(GolModelEntity* jointed) asm("func_8012D4BC");
    virtual void vfunc7() asm("func_8012D4B4");                         // stop

    void func_8012D100(GolFileParser* parser, Unk_8012D950* player, u32 token) asm("func_8012D100");
    void func_8012D2A4(s32 joint, Vec3f* outX, Vec3f* outZ) asm("func_8012D2A4");
    void func_8012D3C8(s32 joint, Vec3f* out) asm("func_8012D3C8");
    void func_8012D5A4() asm("func_8012D5A4");
    void func_8012D61C() asm("func_8012D61C");
    void func_8012D624() asm("func_8012D624");
};
SIZE_ASSERT(Unk_801296E8, 0x14);

#endif
