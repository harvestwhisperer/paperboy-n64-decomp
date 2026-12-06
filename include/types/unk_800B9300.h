#ifndef UNK_800B9300_H
#define UNK_800B9300_H

// tu_C2F00 holds the vtable (an INCLUDE_RODATA until its atlas name is given).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B8BC8.h"

class GolWorldEntity;
class Unk_80113994;
struct Unk_800EC440;
struct Unk_800CFC7C;
struct Unk_8010CF90;
struct Unk_800F3CE8;
struct Unk_800F7678_Entry;

// One command of an object's script (Unk_800EC440): a key the object reacts to and the
// variant it applies to.
struct Unk_800B9300_Cmd {
    /* 0x00 */ s32 key;
    /* 0x04 */ u8 group;   // 0xFF: any
    /* 0x05 */ u8 variant; // 0xFF: any
};

// A round object driven by a script (tu_C2F00): the script (`script`) maps message keys to
// command lists run by func_800FBA94, per state (`state`); it can follow a target, keeps
// variables (`vars`), timers, groups of objects it reacts to and its actions (one per state).
// Subclasses: tu_BD780, tu_C2E50, tu_CA340, tu_CA5E0, tu_CA700, tu_CA7B0, tu_CFE20, tu_D01A0,
// tu_D0250, tu_D03F0, tu_D04A0.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0x0D4 */ u8 state;
    /* 0x0D5 */ u8 action;    // the entry of `actions` in use
    /* 0x0D6 */ u8 anim;      // 0xFF: none
    /* 0x0D7 */ u8 prevState;
    /* 0x0D8 */ Unk_800EC440* script;
    /* 0x0DC */ Unk_8010CF90** actions;  // one per entry of the script
    /* 0x0E0 */ u32 actionCount;
    /* 0x0E4 */ u32 groupCount;
    /* 0x0E8 */ Unk_800B8BC8_Group* groups;
    /* 0x0EC */ s32 groupMask;  // groups whose objects get message 0x33 near this one
    /* 0x0F0 */ f32 nearDistSq; // 15 * 15
    /* 0x0F4 */ u32 timerCount;
    /* 0x0F8 */ Unk_800CFC7C* timers;
    /* 0x0FC */ u32 slowFrames;
    /* 0x100 */ f32 slowRate;   // 1/6
    /* 0x104 */ u32 varCount;
    /* 0x108 */ s32* vars;
    /* 0x10C */ s8 unk10C;
    /* 0x10D */ s8 unk10D;
    /* 0x10E */ u8 pad10E[2];
    /* 0x110 */ Unk_800F7678_Entry* slot;
    /* 0x114 */ Unk_800B4700* sender;   // the message being handled
    /* 0x118 */ Unk_800B9300* other;
    /* 0x11C */ GolWorldEntity* target;
    /* 0x120 */ Vec3f targetPos;
    /* 0x12C */ u32 sphere;     // the sphere last entered or left; 0xFF: none
    /* 0x130 */ Vec3f dir;
    /* 0x13C */ f32 speed;
    /* 0x140 */ f32 animDist;
    /* 0x144 */ f32 animSpeed;
    /* 0x148 */ Unk_800F3CE8* odb;

    Unk_800B9300() asm("func_80101E00");
    virtual void vfunc20(Unk_800CB950 msg) asm("func_80101938");
    virtual ~Unk_800B9300();
    virtual void vfunc24() asm("func_800FB21C");
    virtual void vfunc25() asm("func_80101BC0");
    virtual void vfunc26(u32 steps) asm("func_800FB360");
    virtual s32 vfunc27() asm("func_8010080C");
    virtual void vfunc28() asm("func_800FAEB0");
    virtual s32 vfunc29() asm("func_801017AC");
    virtual void vfunc33(Vec3f* out, f32* speed) asm("func_80101838");
    virtual void vfunc34(Vec3f* dir, f32 speed) asm("func_80101818");
    virtual void vfunc35(Vec3f* offset, s32 part, const char* name) asm("func_800FFF64");
    virtual void vfunc36() asm("func_80100348");
    virtual void vfunc37() asm("func_80100410");
    virtual void vfunc38() asm("func_80100D7C");
    virtual void vfunc41(s32 frames, f32 rate) asm("func_80100CE4");
    virtual void vfunc42() asm("func_80100C40");
    virtual void vfunc55(s32 kind) asm("func_801009EC");
    virtual void vfunc56(f32 scale) asm("func_80100920");
    virtual void vfunc57() asm("func_80101C78");
    virtual void vfunc58(s32 kind, u8 amount) asm("func_800FFCF4");
    virtual void vfunc59(u8 kind) asm("func_80100E50");

    void func_800FAFEC() asm("func_800FAFEC");
    void func_800FB564() asm("func_800FB564");
    void func_800FB67C() asm("func_800FB67C");
    void func_800FB8D0(s32 key) asm("func_800FB8D0");
    void func_800FBA94(u8* code) asm("func_800FBA94");
    void func_800FEFFC(u8 state) asm("func_800FEFFC");
    Unk_800B8BC8* func_800FF28C(u32 group, Vec3f point) asm("func_800FF28C");
    Unk_800B8BC8* func_800FF434(u32 group) asm("func_800FF434");
    Unk_800B8BC8* func_800FF5D4(u32 group) asm("func_800FF5D4");
    Vec3f* func_800FF76C(u32 i) asm("func_800FF76C");
    Vec3f* func_800FF8C8(u32 i) asm("func_800FF8C8");
    Vec3f* func_800FFA20(u32 i) asm("func_800FFA20");
    Vec3f* func_800FFB78(u32 i) asm("func_800FFB78");
    void func_801004D8(Unk_800B8BC8* other, f32 percent) asm("func_801004D8");
    void func_801006EC() asm("func_801006EC");
    void func_801007E0(u32 i, s32 value) asm("func_801007E0");
    void func_80100878(u8 anim, u8 seconds) asm("func_80100878");
    GolWorldEntity* func_80100AEC() asm("func_80100AEC");
    void func_80100AF8(GolWorldEntity* target) asm("func_80100AF8");
    void func_80100B48(Vec3f* pos) asm("func_80100B48");
    void func_80100B68(Vec3f* out) asm("func_80100B68");
    void func_80100BB4(Vec3f* out) asm("func_80100BB4");
    s32 func_80100C08(Unk_80113994* sphere) asm("func_80100C08");
    Unk_800F7678_Entry* func_80100DB8() asm("func_80100DB8");
    void func_80100DC4(Unk_800F7678_Entry* slot) asm("func_80100DC4");
    void func_80100EB8() asm("func_80100EB8");
    void func_80100F30(u32 n) asm("func_80100F30");
    void func_80100F38(Unk_800B8BC8_Group* g) asm("func_80100F38");
    void func_80100F40() asm("func_80100F40");
    Unk_800BC6D0* func_80100F78(s8 i) asm("func_80100F78");
    s32 func_80100FF0(s32 key) asm("func_80100FF0");
    void func_80101030(s32 key, s32 value) asm("func_80101030");
    s32 func_80101078(s32 key) asm("func_80101078");
    Vec3f* func_801010A0(u32 i) asm("func_801010A0");
    u8 func_8010112C(u32 i, Vec3f* pos) asm("func_8010112C");
    Vec3f* func_80101260(u32 i) asm("func_80101260");
    Vec3f* func_80101328(u32 i) asm("func_80101328");
    Vec3f* func_80101418(u32 i, u32 j) asm("func_80101418");
    Unk_800B8BC8* func_801014B4(u32 group) asm("func_801014B4");
    Unk_800B8BC8* func_80101570(u32 group, u32 i) asm("func_80101570");
    char* func_801015E4(char** pc) asm("func_801015E4");
    s32 func_80101630(u8** pc, u8* index) asm("func_80101630");
    void func_801016B0(u32 frames) asm("func_801016B0");
    void func_8010176C(void* cmd) asm("func_8010176C");
    s32 func_8010185C(s32 key) asm("func_8010185C");
    void func_801018B4(s32 key) asm("func_801018B4");
    void func_8010199C() asm("func_8010199C");
    void func_801019EC() asm("func_801019EC");
    void func_80101A08() asm("func_80101A08");
    void func_80101A30() asm("func_80101A30");
    void func_80101A4C() asm("func_80101A4C");
    void func_80101AE8(u32 count, u8* ids) asm("func_80101AE8");
    void func_80101C1C() asm("func_80101C1C");
    void func_80101C44() asm("func_80101C44");
    void func_80101ECC(f32 speed) asm("func_80101ECC");
    f32 func_80101ED4() asm("func_80101ED4");
    u8 func_80101EE0() asm("func_80101EE0");
    s8 func_80101EEC() asm("func_80101EEC");
    s8 func_80101EF8() asm("func_80101EF8");
    u32 func_80101F04() asm("func_80101F04");
    Unk_800B8BC8_Group* func_80101F10() asm("func_80101F10");
    Unk_800EC440* func_80101F1C() asm("func_80101F1C");
    s32 func_80101F28() asm("func_80101F28");
    void func_80101F38(Unk_800EC440* script) asm("func_80101F38");
    GolWorldEntity* func_80101F40() asm("func_80101F40");
    void func_80101F4C(Unk_800F3CE8* odb) asm("func_80101F4C");
};
SIZE_ASSERT(Unk_800B9300, 0x14C);

#endif
