#ifndef UNK_80128FD8_H
#define UNK_80128FD8_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B9300.h"
#include "types/unk_800EFEBC.h"

// The 0x34 bytes at 0x520 of the player (cleared by func_801075D4).
struct Unk_80128FD8_Sub {
    /* 0x00 */ s32 unk0[9];
    /* 0x24 */ u8 pad24[0x30 - 0x24];
    /* 0x30 */ s32 unk30;

    Unk_80128FD8_Sub() asm("func_801075D4");
};
SIZE_ASSERT(Unk_80128FD8_Sub, 0x34);

// The player (paperboy-n64 `ObjDB8`): the object at D_80128FD8 (tu_CA860; vtable D_800BA688,
// constructor func_8010347C, destructor func_80107404; 0x554 bytes, built by func_800F3B5C).
// 0x154..0x190 are the held states of the control actions (Unk_800B5918 sets them), each with a
// bit in `actions` (0x254).
class Unk_80128FD8 : public Unk_800B9300 {
  public:
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ s32 unk150;
    /* 0x154 */ s32 unk154;
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ s32 unk164;
    /* 0x168 */ s32 unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ s32 unk180;
    /* 0x184 */ s32 unk184;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s8 unk194;
    /* 0x195 */ u8 pad195[3];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 unk1A0;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ s32 unk1C4;
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ s32 unk1CC;
    /* 0x1D0 */ f32 unk1D0;
    /* 0x1D4 */ f32 unk1D4;
    /* 0x1D8 */ u32 unk1D8;
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ u8 pad1E0[0x22C - 0x1E0];
    /* 0x22C */ f32 unk22C;
    /* 0x230 */ f32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ s32 unk238;
    /* 0x23C */ Vec3f unk23C;
    /* 0x248 */ Vec3f unk248;
    /* 0x254 */ u32 actions;
    /* 0x258 */ s32 unk258;
    /* 0x25C */ s32 unk25C;
    /* 0x260 */ Unk_800EFEBC unk260;
    /* 0x2CC */ Unk_800EFEBC unk2CC;
    /* 0x338 */ Unk_800EFEBC unk338;
    /* 0x3A4 */ Unk_800EFEBC unk3A4;
    /* 0x410 */ Unk_800EFEBC unk410;
    /* 0x47C */ Unk_800EFEBC unk47C;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ s32 unk4F4;
    /* 0x4F8 */ s32 unk4F8;
    /* 0x4FC */ s32 unk4FC;
    /* 0x500 */ Vec3f unk500;
    /* 0x50C */ Vec3f unk50C;
    /* 0x518 */ u8 unk518;
    /* 0x519 */ u8 pad519[3];
    /* 0x51C */ s32 unk51C;
    /* 0x520 */ Unk_80128FD8_Sub unk520;

    Unk_80128FD8() asm("func_8010347C");
    virtual ~Unk_80128FD8();
    virtual void vfunc44(s32) asm("func_80105C24");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_8010564C");
    virtual void vfunc60(s32 a1, f32 x, f32 y) asm("func_8010747C");

    void func_80106040() asm("func_80106040");
    void func_80106098() asm("func_80106098");
    void func_80106268() asm("func_80106268");
    void func_801062C8() asm("func_801062C8");
    void func_80106364() asm("func_80106364");
    void func_801063C4() asm("func_801063C4");
    void func_80106460() asm("func_80106460");
    void func_801064C0() asm("func_801064C0");
    void func_8010655C() asm("func_8010655C");
    void func_801065BC() asm("func_801065BC");
    void func_80106654() asm("func_80106654");
    void func_801066C8() asm("func_801066C8");
    void func_80106750() asm("func_80106750");
    void func_80106794() asm("func_80106794");
    void func_80106808() asm("func_80106808");
    void func_80106890() asm("func_80106890");
    void func_80106F50() asm("func_80106F50");
    void func_80106F98() asm("func_80106F98");
    void func_80106FD8() asm("func_80106FD8");
    void func_8010700C() asm("func_8010700C");
    void func_80107040() asm("func_80107040");
    void func_80107074() asm("func_80107074");
    void func_801070A8() asm("func_801070A8");
    void func_801070D4() asm("func_801070D4");
    void func_80107100() asm("func_80107100");
    void func_80107124() asm("func_80107124");
    void func_8010712C() asm("func_8010712C");
    void func_80107138() asm("func_80107138");
    void func_80107140() asm("func_80107140");
    void func_8010714C() asm("func_8010714C");
    void func_8010717C() asm("func_8010717C");
    void func_801071AC() asm("func_801071AC");
    void func_801071DC() asm("func_801071DC");
    void func_8010720C() asm("func_8010720C");
    void func_8010723C() asm("func_8010723C");
    void func_8010726C() asm("func_8010726C");
    void func_8010729C() asm("func_8010729C");
    void func_801072CC() asm("func_801072CC");
    void func_801072FC() asm("func_801072FC");
    void func_8010732C() asm("func_8010732C");
    void func_8010735C() asm("func_8010735C");
    void func_80105D84() asm("func_80105D84");
    void func_80105F30() asm("func_80105F30");
    void func_80105F88() asm("func_80105F88");
    void func_80105FE4() asm("func_80105FE4");
    s32 func_80106140() asm("func_80106140");
};
SIZE_ASSERT(Unk_80128FD8, 0x554);

#endif
