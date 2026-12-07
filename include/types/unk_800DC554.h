#ifndef UNK_800DC554_H
#define UNK_800DC554_H

#include "common.h"

class Unk_800B8BC8;
class Unk_800B6950;
class Unk_800CC5A0;
class Unk_801158A8;
struct Unk_800C3A18;

// tu_A2C70: the round's HUD (constructor __12Unk_800DC554, one instance D_80127AD0), owned by the
// screen manager (Unk_800B6950::hud): score, time, papers, power-ups, the medal and the
// "READY/SET/GO" count, drawn on the UI elements it finds by name (func_800DC418).
class Unk_800DC554 {
  public:
    /* 0x00 */ s32 unk0;       // the "IHLT" icon's flash count
    /* 0x04 */ s32 unk4;       // frames the power-up icon keeps its offset
    /* 0x08 */ u8 powerUp;     // the power-up shown
    /* 0x09 */ u8 hintIndex;
    /* 0x0C */ f32 unkC;       // the "IHLT" icon's pulse
    /* 0x10 */ f32 unk10;      // the "IBOS" icon's pulse
    /* 0x14 */ s32 unk14;      // last bonus count
    /* 0x18 */ s32 unk18;      // last paper count
    /* 0x1C */ u32 medal;      // medal reached
    /* 0x20 */ s32 unk20;      // houses at the start
    /* 0x24 */ f32 unk24;      // score text offset
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;      // "SUB" text offset
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;      // power-up icon offset
    /* 0x38 */ f32 unk38;
    /* 0x3C */ Unk_800B8BC8* dumy;  // "DUMY"
    /* 0x40 */ Unk_800B8BC8* puIcon; // "PU3".."PU9"
    /* 0x44 */ Unk_800B8BC8* puf;   // "PUF"
    /* 0x48 */ Unk_800B8BC8* ibos;  // "IBOS"
    /* 0x4C */ Unk_800B8BC8* ihlt;  // "IHLT"
    /* 0x50 */ Unk_800B8BC8* sub;   // "SUB"
    /* 0x54 */ Unk_800B8BC8* scor;  // "SCOR"
    /* 0x58 */ Unk_800B8BC8* time;  // "TIME"

    Unk_800DC554() asm("__12Unk_800DC554");
    ~Unk_800DC554();

    void func_800DA890() asm("func_800DA890");
    void func_800DAC04() asm("func_800DAC04");
    void func_800DACD0(Unk_801158A8* font, Unk_800C3A18* round) asm("func_800DACD0");
    void func_800DAEC8(Unk_801158A8* font, Unk_800CC5A0* names) asm("func_800DAEC8");
    void func_800DB02C(Unk_801158A8* font, Unk_800CC5A0* names) asm("func_800DB02C");
    void func_800DB6E0(Unk_801158A8* font, Unk_800CC5A0* names) asm("func_800DB6E0");
    void func_800DB87C(Unk_800CC5A0* names) asm("func_800DB87C");
    void func_800DBCCC(Unk_800CC5A0* names, Unk_800B6950* ui) asm("func_800DBCCC");
    void func_800DBE1C(s8 value, s8 max, const char* name) asm("func_800DBE1C");
    void func_800DBFD0() asm("func_800DBFD0");
    void func_800DC168(u8 n, char* out) asm("func_800DC168");
    void func_800DC024(Unk_801158A8* font, Unk_800CC5A0* names, Unk_800B6950* ui) asm("func_800DC024");
    void func_800DC160() asm("func_800DC160");
    void func_800DC1EC() asm("func_800DC1EC");
    void func_800DC1F4() asm("func_800DC1F4");
    void func_800DC1FC() asm("func_800DC1FC");
    void func_800DC22C() asm("func_800DC22C");
    void func_800DC260(Unk_801158A8* font, Unk_800CC5A0* names, Unk_800B6950* ui) asm("func_800DC260");
    void func_800DC324() asm("func_800DC324");
    void func_800DC340() asm("func_800DC340");
    void func_800DC3A0() asm("func_800DC3A0");
    void func_800DC3BC() asm("func_800DC3BC");
    void func_800DC418() asm("func_800DC418");
    void func_800DC4D4() asm("func_800DC4D4");
    void func_800DC508() asm("func_800DC508");
    void func_800DC518() asm("func_800DC518");
};
SIZE_ASSERT(Unk_800DC554, 0x5C);

#endif
