#ifndef UNK_800B7B50_H
#define UNK_800B7B50_H

// The vtable stays asm (INCLUDE_RODATA in tu_B1680) until the class's constructor, destructor
// and vtable carry their mangled names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// What an Unk_800B7B50's unk6C points to: the names of its objects, then its caption.
struct Unk_800B7B50_Desc {
    /* 0x00 */ char names[11][5];
    /* 0x37 */ char text[1];
};

// tu_B1680's menu item (vtable _vt.12Unk_800B7B50, constructor __12Unk_800B7B50, destructor _._12Unk_800B7B50):
// a model placed on the skeleton root of its object 9 with a caption; "EOVAL" items write the
// caption one word per line. Its "BY"/"SBBY"/"BYWV" objects play the boy's or the girl's
// animation when shown (func_800E94E8).
class Unk_800B7B50 : public Unk_800B7570 {
  public:
    Unk_800B7B50() asm("__12Unk_800B7B50");
    virtual ~Unk_800B7B50();
    void vfunc24() asm("func_800E97D8");
    void vfunc26(s32 dt) asm("func_800E97F4");
    s32 vfunc27() asm("func_800E92A0");
    void vfunc57() asm("func_800E9824");
    void vfunc60() asm("func_800E9738");
    void vfunc61() asm("func_800E96F8");
    void vfunc62() asm("func_800E9628");
    s32 vfunc63() asm("func_800E98D8");
    s32 vfunc65() asm("func_800E98D0");
    void vfunc64() asm("func_800E98C8");
    void vfunc66() asm("func_800E98C0");
    s32 vfunc69() asm("func_800E98B8");
    void vfunc70() asm("func_800E98B0");
    s32 vfunc67() asm("func_800E98A8");
    void vfunc68() asm("func_800E98A0");
    void vfunc71() asm("func_800E9898");
    void vfunc72() asm("func_800E9890");
    void vfunc73() asm("func_800E9888");
    void vfunc74() asm("func_800E9880");

    void func_800E94E8() asm("func_800E94E8");
};

#endif
