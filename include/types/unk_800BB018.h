#ifndef UNK_800BB018_H
#define UNK_800BB018_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_D04A0's subclass of Unk_800B9300 carrying a second world object (`carried`, made by
// tu_BA380's func_800F2E90): it moves and turns with this one and is handed back to the
// factory on release.
class Unk_800BB018 : public Unk_800B9300 {
  public:
    /* 0x14C */ Unk_800BC580* carried;

    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_801080C0");
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_80108124");
    void func_8010817C(Unk_800BC580* obj) asm("func_8010817C");
    virtual ~Unk_800BB018();
    Unk_800BB018() asm("__12Unk_800BB018");
    virtual void vfunc24() asm("func_801081DC");
    virtual void vfunc26(s32 dt) asm("func_8010829C");
    virtual void vfunc57() asm("func_801082E8");
    Unk_800BC580* func_80108318() asm("func_80108318");
};
SIZE_ASSERT(Unk_800BB018, 0x150);

#endif
