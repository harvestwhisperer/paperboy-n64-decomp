#ifndef UNK_8012A208_H
#define UNK_8012A208_H

// The vtable stays asm (INCLUDE_RODATA in tu_FE470, before the float literals of the functions
// after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

// tu_FE470's menu item (vtable D_8012A208, constructor func_801363FC, destructor func_801363D8;
// 0x198 bytes, made by the UI hub's func_800DF58C): text that scrolls up. Its properties block
// (type 6) holds the lines (Unk_800F1B78_Props6::entries, 0x20 bytes each) and their count; the
// lines fade out at the top and bottom of the window and the hub is told (func_800DD8D8) when
// the last one has gone.
class Unk_8012A208 : public Unk_800B7570 {
  public:
    /* 0x184 */ u32 first;      // the first line drawn
    /* 0x188 */ u32 count;      // the number of lines
    /* 0x18C */ f32 pos;        // the height of the first line
    /* 0x190 */ f32 lineHeight;
    /* 0x194 */ f32 end;        // `pos` at which the last line has left

    Unk_8012A208() asm("func_801363FC");
    virtual ~Unk_8012A208();
    void vfunc24() asm("func_80136430");
    void vfunc26(s32 dt) asm("func_8013644C");
    s32 vfunc27() asm("func_80136140");
    void vfunc57() asm("func_801364DC");
    void vfunc60() asm("func_80136338");
    void vfunc61() asm("func_80136330");
    void vfunc62() asm("func_80136328");
    s32 vfunc63() asm("func_80136320");
    s32 vfunc65() asm("func_80136318");
    void vfunc64() asm("func_80136540");
    void vfunc66() asm("func_80136538");
    s32 vfunc69() asm("func_80136530");
    void vfunc70() asm("func_80136528");
    s32 vfunc67() asm("func_80136520");
    void vfunc68() asm("func_80136518");
    void vfunc71() asm("func_80136510");
    void vfunc72() asm("func_80136508");
    void vfunc73() asm("func_80136500");
    void vfunc74() asm("func_801364F8");
};
SIZE_ASSERT(Unk_8012A208, 0x198);

#endif
