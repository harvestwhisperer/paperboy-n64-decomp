#ifndef UNK_8012AC58_H
#define UNK_8012AC58_H

// The vtable stays asm (INCLUDE_RODATA in tu_FF910): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"
#include "types/vector.h"

class Unk_8004A6AC;
class Unk_800CAFA0;
class Unk_800CDEF0;

// tu_FF910's menu item (vtable D_8012AC58, constructor func_80139A14, destructor func_801399F0;
// 0x190 bytes, made by the UI hub's func_800DF47C): a level's sign on the level-select screen.
// While shown it draws the level's name, its medal ("BRONZE"/"SILVER"/"GOLD"), the points it
// still needs or its "TOTAL"/"of %d" counts and "LEVEL COMPLETE!", the arrows to the
// neighbouring levels ("LRAR"/"LGAR"/"RRAR"/"RGAR", links 6 and 7) and its button prompts;
// the actions turn to a neighbour (playing one of four turn animations, D_801481F0) or start
// the level (vfunc62).
class Unk_8012AC58 : public Unk_800B7570 {
  public:
    /* 0x184 */ s32 shown;    // the sign is the shown one
    /* 0x188 */ s32 turning;  // a turn animation is playing
    /* 0x18C */ s32 unk18C;

    Unk_8012AC58() asm("func_80139A14");
    virtual ~Unk_8012AC58();
    void vfunc24() asm("func_80139A48");
    void vfunc26(s32 dt) asm("func_80138C08");
    s32 vfunc27() asm("func_80138320");
    void vfunc57() asm("func_80139C98");
    void vfunc60() asm("func_80138F98");
    void vfunc61() asm("func_801399E8");
    void vfunc62() asm("func_801390CC");
    s32 vfunc63() asm("func_8013937C");
    s32 vfunc65() asm("func_801395CC");
    void vfunc64() asm("func_80139DCC");
    void vfunc66() asm("func_80139DC4");
    s32 vfunc69() asm("func_80139800");
    void vfunc70() asm("func_80139DBC");
    s32 vfunc67() asm("func_80139718");
    void vfunc68() asm("func_80139DB4");
    void vfunc71() asm("func_80139DAC");
    void vfunc72() asm("func_80139DA4");
    void vfunc73() asm("func_80139D9C");
    void vfunc74() asm("func_80139D94");

    void func_801375E0() asm("func_801375E0");  // the arrows and the points still needed
    void func_80137AD0() asm("func_80137AD0");  // the medal
    void func_80137DD4(Unk_8004A6AC* save, Unk_800CAFA0* rec, Unk_800CDEF0* level, s32 index)
        asm("func_80137DD4");                   // the counts, "LEVEL COMPLETE!"
    void func_80138170(Unk_800CAFA0* rec) asm("func_80138170"); // "SCORE"/"TOTAL"
    void func_801386F4(Unk_800B7570* info, s8 index) asm("func_801386F4"); // the info panel
    void func_80139264() asm("func_80139264");  // finds the first level not yet open
    static void func_80139A64() asm("func_80139A64");
    void func_80139A7C() asm("func_80139A7C");
    void func_80139A84(s32 dt) asm("func_80139A84");
    static void func_80139B64(Vec3f* pos) asm("func_80139B64");
    void func_80139BF4() asm("func_80139BF4");
    void func_80139BFC(const char* text) asm("func_80139BFC");
    void func_80139C90() asm("func_80139C90");
    static void func_80139D30() asm("func_80139D30");
    static char* func_80139D44() asm("func_80139D44");
    static void func_80139D50(const char* name) asm("func_80139D50");
    static s32 func_80139D74() asm("func_80139D74");
    static s8 func_80139D84() asm("func_80139D84");
};
SIZE_ASSERT(Unk_8012AC58, 0x190);

#endif
