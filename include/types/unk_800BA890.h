#ifndef UNK_800BA890_H
#define UNK_800BA890_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_CFE20's subclass of Unk_800B9300 (made by tu_BA380's func_800F3AF8): each update it tells
// the objects of its list it touches (message 0x3B); vfunc59 hands the player what it carries.
class Unk_800BA890 : public Unk_800B9300 {
  public:
    virtual void vfunc59(u8 event) asm("func_80107A40");
    virtual ~Unk_800BA890();
    Unk_800BA890() asm("__12Unk_800BA890");
    virtual void vfunc24() asm("func_80107C58");
    virtual void vfunc26(s32 dt) asm("func_80107C74");
    virtual void vfunc57() asm("func_80107D9C");
};

#endif
