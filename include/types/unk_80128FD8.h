#ifndef UNK_80128FD8_H
#define UNK_80128FD8_H

// The vtable stays asm (INCLUDE_RODATA in tu_CA860) and the inline members are emitted there
// (as ordinary functions while the TU is not whole): this keeps the compiler from emitting them.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B9300.h"
#include "types/unk_800EFF10.h"

class Unk_80001820;

// One trick of the table D_80128740 (137 entries): awarded when the four turn counts of an
// Unk_80128FD8_Tricks reach `count`; `name` ("NO WAY", "KING%CSPIN", ...) and `label` are
// shown, `points` scored and sound `sfx` played.
struct Unk_80128FD8_Trick {
    /* 0x0 */ const char* name;
    /* 0x4 */ const char* label;
    /* 0x8 */ s8 count[4];
    /* 0xC */ s16 points;
    /* 0xE */ s16 sfx;
};
SIZE_ASSERT(Unk_80128FD8_Trick, 0x10);

// The trick counter of a jump (the player's at 0x520; tu_D1840 uses it too): two angles that wrap at
// pi/2, counting the quarter turns in each direction, then the best trick of D_80128740 those
// counts make.
class Unk_80128FD8_Tricks {
  public:
    /* 0x00 */ s32 turns[4];
    /* 0x10 */ f32 angle[2];
    /* 0x18 */ f32 rate[2];
    /* 0x20 */ const char* label;
    /* 0x24 */ const char* name;
    /* 0x28 */ s32 shown;  // points shown ("+%d")
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 points;

    void func_80102480(f32 da, f32 db) asm("func_80102480");
    s32 func_8010269C() asm("func_8010269C");
    void func_80107500(const char* label, s32 shown, s32 unk) asm("func_80107500");

    // Inline in the original header; emitted in tu_CA860 as func_801075D4.
    Unk_80128FD8_Tricks() {
        turns[0] = 0;
        turns[1] = 0;
        turns[2] = 0;
        turns[3] = 0;
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        rate[0] = 0.0f;
        rate[1] = 0.0f;
        label = NULL;
        points = 0;
    }

    // Starts a jump: no turns, angles 0, rates 1 (inline; emitted as func_801075A4__19Unk_80128FD8_Tricks).
    void func_801075A4() {
        turns[3] = 0;
        turns[2] = 0;
        turns[1] = 0;
        turns[0] = 0;
        angle[1] = 0.0f;
        angle[0] = 0.0f;
        rate[1] = 1.0f;
        rate[0] = 1.0f;
    }
};
SIZE_ASSERT(Unk_80128FD8_Tricks, 0x34);

// The player (paperboy-n64 `ObjDB8`): the object at D_80128FD8 (tu_CA860; vtable _vt.12Unk_80128FD8,
// constructor __12Unk_80128FD8, destructor _._12Unk_80128FD8; 0x554 bytes, built by func_800F3B5C).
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
    /* 0x1D8 */ s32 unk1D8;
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ char unk1E0[0x20];
    /* 0x200 */ u8 pad200[0x22C - 0x200];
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
    /* 0x520 */ Unk_80128FD8_Tricks tricks;

    // The vtable's own slots (func_8010747C) and the overrides, in ROM order.
    virtual void vfunc28() asm("func_80102808");
    virtual void vfunc26(s32 dt) asm("func_80102C30");
    void func_80103200() asm("func_80103200");
    void func_8010335C() asm("func_8010335C");
    Unk_80128FD8() asm("__12Unk_80128FD8");
    virtual void vfunc35(Vec3f* offset, Vec3f* v, const char* name) asm("func_8010359C");
    virtual void vfunc59(u8 event) asm("func_80103B14");
    Unk_800B8BC8* func_80104568() asm("func_80104568");
    void func_80104744(s32 a1) asm("func_80104744");
    virtual void vfunc58(s32 kind, u8 value) asm("func_8010499C");
    virtual s32 vfunc27() asm("func_80104BA8");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_8010564C");
    void func_80105878() asm("func_80105878");
    s32 func_80105A24() asm("func_80105A24");
    s32 func_80105AF0() asm("func_80105AF0");
    virtual void vfunc44(s32 id) asm("func_80105C24");
    virtual void vfunc22() asm("func_80105CF0");
    s32 func_80105D48() asm("func_80105D48");
    void func_80105D84() asm("func_80105D84");
    s32 func_80105E24() asm("func_80105E24");
    void func_80105E74(s8 id, s32 a2) asm("func_80105E74");
    void func_80105EB4(const char* str) asm("func_80105EB4");
    void func_80105F10(s32 a1) asm("func_80105F10");
    void func_80105F30() asm("func_80105F30");
    void func_80105F88() asm("func_80105F88");
    void func_80105FE4() asm("func_80105FE4");
    void func_80106040() asm("func_80106040");
    void func_80106098() asm("func_80106098");
    virtual void vfunc53(Unk_800B8BC8* other) asm("func_801060F4");
    s32 func_80106110() asm("func_80106110");
    s32 func_80106140() asm("func_80106140");
    virtual void vfunc37() asm("func_80106220");
    virtual void vfunc36() asm("func_80106244");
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
    void func_801068D4(s32 msg) asm("func_801068D4");
    void func_8010691C() asm("func_8010691C");
    Unk_800B9300* func_80106A18() asm("func_80106A18");
    static s32 func_80106A4C(Unk_800B8BC8* obj) asm("func_80106A4C");
    static s32 func_80106AAC(Unk_800B8BC8* obj) asm("func_80106AAC");
    void func_80106AEC(s32 a1) asm("func_80106AEC");
    virtual void vfunc42() asm("func_80106B20");
    void func_80106B94(s32 a1) asm("func_80106B94");
    void func_80106C74() asm("func_80106C74");
    void func_80106D08(const char* name) asm("func_80106D08");
    void func_80106D44() asm("func_80106D44");
    void func_80106D84(s32 t) asm("func_80106D84");
    s32 func_80106DA0(s32 n) asm("func_80106DA0");
    s32 func_80106EA4(s32 n) asm("func_80106EA4");
    void func_80106F50() asm("func_80106F50");
    void func_80106F98() asm("func_80106F98");
    void func_80106FB4() asm("func_80106FB4");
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
    virtual ~Unk_80128FD8();
    virtual void vfunc24() asm("func_80107430");
    virtual void vfunc60(s32 a1, f32 x, f32 y) asm("func_8010747C");
    virtual void vfunc57() asm("func_8010749C");

    // Accessors (inline in the original header).
    void func_80107604(Vec3f* out) asm("func_80107604");
    void func_80107624(Vec3f* out) asm("func_80107624");
    s32 func_80107644() asm("func_80107644");
    s32 func_80107650() asm("func_80107650");
    void func_8010765C(s32 v) asm("func_8010765C");
    s32 func_80107664() asm("func_80107664");
    void func_80107670(u32 bits) asm("func_80107670");
    void func_80107680() asm("func_80107680");
    u32 func_80107688() asm("func_80107688");
    s32 func_80107694() asm("func_80107694");
    s32 func_801076A0() asm("func_801076A0");
    s32 func_801076AC() asm("func_801076AC");
    s32 func_801076B8() asm("func_801076B8");
    s32 func_801076C4() asm("func_801076C4");
    Unk_800EFEBC* func_801076D0() asm("func_801076D0");
    Unk_800EFEBC* func_801076D8() asm("func_801076D8");
    Unk_800EFEBC* func_801076E0() asm("func_801076E0");
    Unk_800EFEBC* func_801076E8() asm("func_801076E8");
    Unk_800EFEBC* func_801076F0() asm("func_801076F0");
    Unk_800EFEBC* func_801076F8() asm("func_801076F8");
    s32 func_80107700() asm("func_80107700");
    void func_8010770C(f32 v) asm("func_8010770C");
    f32 func_80107714() asm("func_80107714");
    void func_80107720(Vec3f* v) asm("func_80107720");
    void func_80107740(Vec3f* out) asm("func_80107740");
    void func_80107760(Vec3f* v) asm("func_80107760");
    void func_80107780(Vec3f* out) asm("func_80107780");
    f32 func_801077A0() asm("func_801077A0");
    void func_801077AC(f32 v) asm("func_801077AC");
    s32 func_801077B4() asm("func_801077B4");
    f32 func_801077C0() asm("func_801077C0");
    f32 func_801077CC() asm("func_801077CC");
    s32 func_801077D8() asm("func_801077D8");
    void func_801077FC() asm("func_801077FC");
    void func_80107804() asm("func_80107804");
    void func_80107810() asm("func_80107810");
    void func_80107818() asm("func_80107818");
    void func_80107824(s32 v) asm("func_80107824");
    void func_8010782C(s32 v) asm("func_8010782C");
    void func_80107834(s32 v) asm("func_80107834");
    void func_8010783C(s32 v) asm("func_8010783C");
    void func_80107860(s32 v) asm("func_80107860");
    s32 func_80107884() asm("func_80107884");
    void func_80107890(s32 v) asm("func_80107890");
    s32 func_80107898() asm("func_80107898");
    s32 func_801078A4() asm("func_801078A4");
    s32 func_801078B0() asm("func_801078B0");
    s32 func_801078BC() asm("func_801078BC");
    s32 func_801078CC() asm("func_801078CC");
    s32 func_801078E8() asm("func_801078E8");
    s32 func_80107904() asm("func_80107904");
    s32 func_80107910() asm("func_80107910");
    s32 func_8010791C() asm("func_8010791C");
    s32 func_80107928() asm("func_80107928");
    s32 func_80107934() asm("func_80107934");
    s32 func_80107954() asm("func_80107954");
    s32 func_80107960() asm("func_80107960");
    s32 func_8010796C() asm("func_8010796C");
    s32 func_80107978() asm("func_80107978");
    s32 func_80107984() asm("func_80107984");
    s32 func_80107990() asm("func_80107990");
    s32 func_8010799C() asm("func_8010799C");
    s32 func_801079A8() asm("func_801079A8");
    s32 func_801079B4() asm("func_801079B4");
    s32 func_801079C0() asm("func_801079C0");
    s32 func_801079CC() asm("func_801079CC");
    s32 func_801079D8() asm("func_801079D8");
    s32 func_801079E4() asm("func_801079E4");
    s32 func_801079F0() asm("func_801079F0");
    s32 func_801079FC() asm("func_801079FC");
    s32 func_80107A08() asm("func_80107A08");
    static s32 func_80107A14() asm("func_80107A14");
    static Unk_80128FD8* func_80107A24() asm("func_80107A24");
};
SIZE_ASSERT(Unk_80128FD8, 0x554);

#endif
