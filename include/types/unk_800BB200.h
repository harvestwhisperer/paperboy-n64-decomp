#ifndef UNK_800BB200_H
#define UNK_800BB200_H

#include "common.h"

class Unk_800B9300;

// vfunc2's parameter, which each behaviour reads its own way (passed in a register).
union Unk_800BB200_Arg {
    void* p;
    f32 f;
    s32 i;
};

// The base of the behaviours tu_D5370's factory makes (tu_D07B0 .. tu_D9020): a kind (`kind`,
// 0x27 here), the object it drives (`obj`), then the vtable. Its virtuals do nothing; the
// destructor is not virtual (the factory deletes through this class).
class Unk_800BB200 {
  public:
    /* 0x0 */ s32 kind;
    /* 0x4 */ Unk_800B9300* obj;
    /* 0x8 */ // vtable

    ~Unk_800BB200();
    Unk_800BB200() asm("__12Unk_800BB200");
    virtual void vfunc1(s32 kind, Unk_800B9300* obj) asm("func_801083A0"); // sets both
    virtual void vfunc2(Unk_800BB200_Arg arg) asm("func_80108390");
    virtual void vfunc3() asm("func_80108388");                // starts
    virtual void vfunc4(s32 dt) asm("func_80108380");          // updates (dt in ms)
    virtual void vfunc5() asm("func_801083C0");
    virtual void vfunc6() asm("func_801083B8");

    void func_80108398() asm("func_80108398");
    s32 func_801083AC() asm("func_801083AC");
};
SIZE_ASSERT(Unk_800BB200, 0xC);

#endif
