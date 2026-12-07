#ifndef UNK_800B6950_H
#define UNK_800B6950_H

// The vtable stays asm (INCLUDE_RODATA in tu_A2C70): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B85A8.h"
#include "types/vector.h"

class Unk_800B7570;
class Unk_800CC5A0;
class Unk_800DC554;
struct Unk_800CEAC0;
struct Unk_800D5E54;

// The result code that ends an action table (pal has two more codes).
#if defined(VERSION_PAL)
#define UI_ACTIONS_END 0x70
#else
#define UI_ACTIONS_END 0x6E
#endif

// One entry of a screen manager's action tables (D_80128014..D_80128028, UI_ACTIONS_END ends a
// table): a result code, an element's name and the element, found by name when the table is
// chosen.
struct Unk_800B6950_Action {
    /* 0x0 */ s32 result;
    /* 0x4 */ const char* name;
    /* 0x8 */ Unk_800B7570* element;
};
SIZE_ASSERT(Unk_800B6950_Action, 0xC);

// tu_A2C70: the menu/HUD screen manager (constructor __12Unk_800B6950, one instance D_80128010):
// each game state makes one; it builds the UI's elements from the level data (func_800DCA68),
// shows a screen's elements (a chain through links[UI_LINK_NEXT]) by its four-letter name
// (func_800DCED4), routes the pad's actions to the focused element and draws the round's HUD
// (Unk_800DC554). pal's is 4 bytes larger (a word at 0x12C).
class Unk_800B6950 : public Unk_800B85A8 {
  public:
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 actionCounts[6]; // entries of the action tables D_80128014..D_80128028
    /* 0x03C */ s32 result;
    /* 0x040 */ Unk_800D5E54* unk40; // D_80127700
    /* 0x044 */ Unk_800CC5A0* names; // D_80127310
    /* 0x048 */ Unk_800B7570* screen;  // first element of the shown screen
    /* 0x04C */ Unk_800B7570* focus;
    /* 0x050 */ Unk_800B7570* prevFocus;
    /* 0x054 */ Unk_800B7570* prevScreen;
    /* 0x058 */ Unk_800DC554* hud;
    /* 0x05C */ Unk_800B7570* unk5C;
    /* 0x060 */ s32 unk60;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ char unk80[0x9E - 0x80];
    /* 0x09E */ char unk9E[0xAA - 0x9E];
    /* 0x0AA */ char unkAA[0xB0 - 0xAA];
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ s32 unkB8;
    /* 0x0BC */ s32 unkBC;
    /* 0x0C0 */ s32 unkC0;
    /* 0x0C4 */ s32 unkC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ char unkCC[0xD6 - 0xCC];
    /* 0x0D6 */ char unkD6[0xEC - 0xD6];
    /* 0x0EC */ Vec3f unkEC;
    /* 0x0F8 */ Vec3f unkF8;
    /* 0x104 */ u8 unk104[0x128 - 0x104];
    /* 0x128 */ f32 unk128;
#if defined(VERSION_PAL)
    /* 0x12C */ s32 unk12C;
    /* 0x130 */ s32 timer;
#else
    /* 0x12C */ s32 timer;
#endif

    Unk_800B6950() asm("__12Unk_800B6950");
    virtual ~Unk_800B6950();
    virtual void vfunc4(s32 dt) asm("func_800DD6BC");
    virtual void vfunc5() asm("func_800DC5C0");
    virtual void vfunc6() asm("func_800DE6E8");

    void func_800DC944() asm("func_800DC944");
    Unk_800B7570* func_800DCA68(Unk_800CEAC0* desc, s32 a2) asm("func_800DCA68");
    void func_800DCED4(const char* name) asm("func_800DCED4");
    s32 func_800DCFF0() asm("func_800DCFF0");
    void func_800DD2C0(u32 dt) asm("func_800DD2C0");
    s32 func_800DD7BC(Unk_800B7570* element) asm("func_800DD7BC");
    void func_800DD8D8(u32 action) asm("func_800DD8D8");
    void func_800DDCA4(Unk_800B7570* screen) asm("func_800DDCA4");
    void func_800DDF90() asm("func_800DDF90");
    void func_800DE3FC(const char* text) asm("func_800DE3FC");
    void func_800DE498(const char* text) asm("func_800DE498");
    void func_800DE4F4(const char* text) asm("func_800DE4F4");
    void func_800DE5AC() asm("func_800DE5AC");
    void func_800DE6AC(s32 value) asm("func_800DE6AC");
    Unk_800B7570* func_800DE7A0(Unk_800B7570* e) asm("func_800DE7A0");
    Unk_800B7570* func_800DE7C0(Unk_800B7570* e) asm("func_800DE7C0");
    void func_800DE7E0(const char* name) asm("func_800DE7E0");
    void func_800DE81C(Unk_800B7570* e) asm("func_800DE81C");
    void func_800DE878() asm("func_800DE878");
    void func_800DE8F4(s32 id) asm("func_800DE8F4");
    void func_800DE930() asm("func_800DE930");
    void func_800DEA00() asm("func_800DEA00");
    void func_800DEA98() asm("func_800DEA98");
    void func_800DEB30() asm("func_800DEB30");
    void func_800DEBC4() asm("func_800DEBC4");
    void func_800DEC5C() asm("func_800DEC5C");
    void func_800DECF0() asm("func_800DECF0");
    void func_800DED84() asm("func_800DED84");
    Unk_800B8BC8* func_800DEE3C(const char* name) asm("func_800DEE3C");
    void func_800DEE5C() asm("func_800DEE5C");
    void func_800DEEC8(Unk_800B7570* e) asm("func_800DEEC8");
    void func_800DEF34(Unk_800B8BC8* e) asm("func_800DEF34");
    void func_800DEF50() asm("func_800DEF50");
    void func_800DF020(Unk_800B7570* e) asm("func_800DF020");
    void func_800DF0D8(Unk_800B7570* e) asm("func_800DF0D8");
    void func_800DF134(Unk_800B8BC8* e) asm("func_800DF134");
    Unk_800B7570* func_800DF190(Unk_800CEAC0* desc) asm("func_800DF190");
    void func_800DF21C(Unk_800CEAC0* desc, Unk_800B7570* e) asm("func_800DF21C");
    Unk_800B7570* func_800DF25C(Unk_800CEAC0* desc) asm("func_800DF25C");
    Unk_800B7570* func_800DF2E4(Unk_800CEAC0* desc) asm("func_800DF2E4");
    Unk_800B7570* func_800DF36C(Unk_800CEAC0* desc) asm("func_800DF36C");
    Unk_800B7570* func_800DF3F4(Unk_800CEAC0* desc) asm("func_800DF3F4");
    Unk_800B7570* func_800DF47C(Unk_800CEAC0* desc) asm("func_800DF47C");
    Unk_800B7570* func_800DF504(Unk_800CEAC0* desc) asm("func_800DF504");
    Unk_800B7570* func_800DF58C(Unk_800CEAC0* desc) asm("func_800DF58C");
    Unk_800B7570* func_800DF614(Unk_800CEAC0* desc) asm("func_800DF614");
    Unk_800B7570* func_800DF69C(Unk_800CEAC0* desc) asm("func_800DF69C");
    Unk_800B7570* func_800DF724(Unk_800CEAC0* desc) asm("func_800DF724");
    Unk_800B7570* func_800DF7AC(Unk_800CEAC0* desc) asm("func_800DF7AC");
    Unk_800B7570* func_800DF834(Unk_800CEAC0* desc) asm("func_800DF834");
    Unk_800B7570* func_800DF8BC(Unk_800CEAC0* desc) asm("func_800DF8BC");
    Unk_800B7570* func_800DF944(Unk_800CEAC0* desc) asm("func_800DF944");
    void func_800DF9C8() asm("func_800DF9C8");
    void func_800DFADC(s32 value) asm("func_800DFADC");
    Unk_800B7570* func_800DFAE4() asm("func_800DFAE4");
    char* func_800DFAF0() asm("func_800DFAF0");
    char* func_800DFAF8() asm("func_800DFAF8");
    s32 func_800DFB00() asm("func_800DFB00");
    s32 func_800DFB0C() asm("func_800DFB0C");
    s32 func_800DFB18() asm("func_800DFB18");
    char* func_800DFB24() asm("func_800DFB24");
    char* func_800DFB2C() asm("func_800DFB2C");
    char* func_800DFB34() asm("func_800DFB34");
    s32 func_800DFB3C() asm("func_800DFB3C");
    s32 func_800DFB48() asm("func_800DFB48");
    Unk_800B7570* func_800DFB54() asm("func_800DFB54");
    Unk_800B7570* func_800DFB60() asm("func_800DFB60");
    s32 func_800DFB6C() asm("func_800DFB6C");
    s32 func_800DFB78() asm("func_800DFB78");
    s32 func_800DFB84() asm("func_800DFB84");
    s32 func_800DFB90() asm("func_800DFB90");
    s32 func_800DFB9C() asm("func_800DFB9C");
    f32 func_800DFBA8() asm("func_800DFBA8");
    void func_800DFBB4(Unk_800B7570* e) asm("func_800DFBB4");
    void func_800DFBBC() asm("func_800DFBBC");
    void func_800DFBC4(const char* text) asm("func_800DFBC4");
    void func_800DFBF4(const char* text) asm("func_800DFBF4");
    void func_800DFC24(s32 value) asm("func_800DFC24");
    void func_800DFC2C(s32 value) asm("func_800DFC2C");
    void func_800DFC34(s32 value) asm("func_800DFC34");
    void func_800DFC3C(s32 value) asm("func_800DFC3C");
    void func_800DFC44(Unk_800B7570* e) asm("func_800DFC44");
    void func_800DFC4C(Unk_800B7570* e) asm("func_800DFC4C");
    void func_800DFC54(s32 value) asm("func_800DFC54");
    void func_800DFC5C(s32 value) asm("func_800DFC5C");
    void func_800DFC64(s32 value) asm("func_800DFC64");
    void func_800DFC6C(s32 value) asm("func_800DFC6C");
    void func_800DFC74(s32 value) asm("func_800DFC74");
    void func_800DFC7C(s32 value) asm("func_800DFC7C");
    void func_800DFC84(s32 value) asm("func_800DFC84");
    void func_800DFC8C(f32 value) asm("func_800DFC8C");
    void func_800DFC94(Unk_800B7570* e) asm("func_800DFC94");
    Unk_800B7570* func_800DFC9C() asm("func_800DFC9C");
    Unk_800B7570* func_800DFCA8() asm("func_800DFCA8");
    static Unk_800B6950* func_800DFCB4() asm("func_800DFCB4");
#if defined(VERSION_PAL)
    s32 func_pal_800DFCAC() asm("func_pal_800DFCAC");
#endif
#if defined(VERSION_PAL)
    void func_pal_800DFCB8(s32 value) asm("func_pal_800DFCB8");
#endif
    s32 func_800DE530(u8 level) asm("func_800DE530");
    s32 func_800DE67C() asm("func_800DE67C");
    u32 func_800DE778(const char* level) asm("func_800DE778");
};
#if defined(VERSION_PAL)
SIZE_ASSERT(Unk_800B6950, 0x134);
#else
SIZE_ASSERT(Unk_800B6950, 0x130);
#endif

#endif
