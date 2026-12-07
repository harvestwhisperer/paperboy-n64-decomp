#ifndef UNK_801299F0_H
#define UNK_801299F0_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/unk_80003BF8.h"

struct GolCameraBase;
struct GolFileParser;
class GolRenderDevice;
class GolStringTable;
class Unk_80003278;
class Unk_80004100;
class Unk_800029A8;
struct Unk_80002AC8;
class Unk_80129B60;
class Unk_80129BC8;
class Unk_80129C10;
class Unk_80129C98;
class Unk_80129D10;
class Unk_80129D60;
class Unk_80129DA0;
class Unk_80129ED0;
class Unk_8012C960;
class Unk_8012D0D0;
class Unk_8012D934;
class Unk_80142D84;
class Unk_801346BC;

// Places Unk_801299F0's vptr before its data: one slot per effect kind (tokens 0x50..0x5B),
// called with an effect name and the event (tu_108B60's events call slots 9 and 10).
class Unk_801299F0_Base {
  public:
    /* 0x00 */ // vptr

    virtual void vfunc1(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc2(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc3(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc4(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc5(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc6(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc7(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc8(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc9(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc10(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc11(void* a1, const char* name, Unk_8012C960* event) = 0;
    virtual void vfunc12(void* a1, const char* name, Unk_8012C960* event) = 0;
};

// A scene (tu_F5C80): the elements of a ".ceb" file (binary; else a text file): `.emb` sets
// (tu_FD0A0) with their tu_10FA40 resources, ".srf" string tables, fonts, image sets, sound
// banks, seven kinds of tu_F5430 scene elements found by name, and twelve kinds of effects that
// switch elements by name. The cinema (tu_88A80) plays its movies with one; the scene's listener
// hears its sounds.
class Unk_801299F0 : public Unk_801299F0_Base {
  public:
    /* 0x000 */ // vptr
    /* 0x004 */ Unk_80003278* platform;    // non-NULL once loaded
    /* 0x008 */ GolRenderDevice* device;
    /* 0x00C */ Unk_80003BF8* sound;
    /* 0x010 */ Unk_80142D84* movies;
    /* 0x014 */ Unk_8003C700 listener;
    /* 0x064 */ Unk_801346BC* unk64;       // made for the token-0x60 elements
    /* 0x068 */ u32 embCount;              // token 0x27
    /* 0x06C */ Unk_80129ED0* embs;
    /* 0x070 */ Unk_8012D0D0* mafs;        // one per .emb set
    /* 0x074 */ char (*embNames)[9];
    /* 0x078 */ u32 stringTableCount;      // token 0x28
    /* 0x07C */ GolStringTable* stringTables;
    /* 0x080 */ char (*stringTableNames)[13];
    /* 0x084 */ u32 soundBankCount;        // token 0x5C
    /* 0x088 */ Unk_80004100** soundBanks;
    /* 0x08C */ char (*soundBankNames)[9];
    /* 0x090 */ u32 fontCount;             // token 0x29
    /* 0x094 */ Unk_800029A8** fonts;
    /* 0x098 */ char (*fontNames)[9];
    /* 0x09C */ u32 imageCount;            // token 0x2A
    /* 0x0A0 */ Unk_80002AC8** images;
    /* 0x0A4 */ char (*imageNames)[9];
    // the scene elements by kind (token): a name table, the count, the array
    /* 0x0A8 */ GolNameTable names2B;
    /* 0x0B4 */ u32 count2B;
    /* 0x0B8 */ Unk_80129DA0* elems2B;
    /* 0x0BC */ GolNameTable names2F;
    /* 0x0C8 */ u32 count2F;
    /* 0x0CC */ Unk_80129C10* elems2F;
    /* 0x0D0 */ GolNameTable names36;
    /* 0x0DC */ u32 count36;
    /* 0x0E0 */ Unk_80129C98* elems36;
    /* 0x0E4 */ GolNameTable names3C;
    /* 0x0F0 */ u32 count3C;
    /* 0x0F4 */ Unk_80129BC8* elems3C;
    /* 0x0F8 */ GolNameTable names60;
    /* 0x104 */ u32 count60;
    /* 0x108 */ Unk_80129D60* elems60;
    /* 0x10C */ GolNameTable names3F;
    /* 0x118 */ u32 count3F;
    /* 0x11C */ Unk_80129D10* elems3F;
    /* 0x120 */ GolNameTable names4D;
    /* 0x12C */ u32 count4D;
    /* 0x130 */ Unk_80129B60* elems4D;
    // the effects by kind (token): the count, the array, the first effect of each name
    /* 0x134 */ u32 effectCount50;
    /* 0x138 */ Unk_8012D934* effects50;
    /* 0x13C */ GolNameTable effectNames50;
    /* 0x148 */ u32 effectCount51;
    /* 0x14C */ Unk_8012D934* effects51;
    /* 0x150 */ GolNameTable effectNames51;
    /* 0x15C */ u32 effectCount52;
    /* 0x160 */ Unk_8012D934* effects52;
    /* 0x164 */ GolNameTable effectNames52;
    /* 0x170 */ u32 effectCount53;
    /* 0x174 */ Unk_8012D934* effects53;
    /* 0x178 */ GolNameTable effectNames53;
    /* 0x184 */ u32 effectCount54;
    /* 0x188 */ Unk_8012D934* effects54;
    /* 0x18C */ GolNameTable effectNames54;
    /* 0x198 */ u32 effectCount55;
    /* 0x19C */ Unk_8012D934* effects55;
    /* 0x1A0 */ GolNameTable effectNames55;
    /* 0x1AC */ u32 effectCount56;
    /* 0x1B0 */ Unk_8012D934* effects56;
    /* 0x1B4 */ GolNameTable effectNames56;
    /* 0x1C0 */ u32 effectCount57;
    /* 0x1C4 */ Unk_8012D934* effects57;
    /* 0x1C8 */ GolNameTable effectNames57;
    /* 0x1D4 */ u32 effectCount58;
    /* 0x1D8 */ Unk_8012D934* effects58;
    /* 0x1DC */ GolNameTable effectNames58;
    /* 0x1E8 */ u32 effectCount59;
    /* 0x1EC */ Unk_8012D934* effects59;
    /* 0x1F0 */ GolNameTable effectNames59;
    /* 0x1FC */ u32 effectCount5A;
    /* 0x200 */ Unk_8012D934* effects5A;
    /* 0x204 */ GolNameTable effectNames5A;
    /* 0x210 */ u32 effectCount5B;
    /* 0x214 */ Unk_8012D934* effects5B;
    /* 0x218 */ GolNameTable effectNames5B;
    /* 0x224 */ GolStringTable* stringTable0; // replaces string table 0 when set

    Unk_801299F0();
    virtual ~Unk_801299F0();
    void func_8012DB5C() asm("func_8012DB5C");                    // clears the pointers and counts
    void func_8012DC50(Unk_80003278* platform, GolRenderDevice* device, Unk_80003BF8* sound,
                       Unk_80142D84* movies, const char* name, s32 binary) asm("func_8012DC50");
    void func_8012E22C() asm("func_8012E22C");                    // frees everything
    void func_8012E984(GolFileParser* parser) asm("func_8012E984");
    void func_8012EBA4(GolFileParser* parser) asm("func_8012EBA4");
    void func_8012ED88() asm("func_8012ED88");
    void func_8012EEAC(GolFileParser* parser) asm("func_8012EEAC");
    void func_8012F050(GolFileParser* parser) asm("func_8012F050");
    void func_8012F1B8(GolFileParser* parser) asm("func_8012F1B8");
    void func_8012F320(GolFileParser* parser) asm("func_8012F320");
    void func_8012F4E8(GolFileParser* parser) asm("func_8012F4E8");
    void func_8012F6B0(GolFileParser* parser) asm("func_8012F6B0");
    void func_8012F878(GolFileParser* parser) asm("func_8012F878");
    void func_8012FA40(GolFileParser* parser) asm("func_8012FA40");
    void func_8012FC5C(GolFileParser* parser) asm("func_8012FC5C");
    void func_8012FE28(GolFileParser* parser) asm("func_8012FE28");
    void func_8012FFFC(GolFileParser* parser, s32 token, u32* count, Unk_8012D934** effects,
                       GolNameTable* names) asm("func_8012FFFC");
    void func_8013038C(s32 dt) asm("func_8013038C");
    void func_80130564(GolCameraBase* camera) asm("func_80130564");
    void func_801306DC() asm("func_801306DC");
    GolStringTable* func_80130858(u32 i) asm("func_80130858");
    void* func_80130888(const char* name) asm("func_80130888");
    void* func_801308A8(const char* name) asm("func_801308A8");
    void* func_801308C8(const char* name) asm("func_801308C8");
    void func_801308E8(GolRenderDevice* device) asm("func_801308E8");
    void func_801309D4(GolRenderDevice* device) asm("func_801309D4");
    void func_80130A4C(GolRenderDevice* device) asm("func_80130A4C");
    virtual void vfunc12(void* a1, const char* name, Unk_8012C960* event) asm("func_80130ACC");
    virtual void vfunc11(void* a1, const char* name, Unk_8012C960* event) asm("func_80130B2C");
    virtual void vfunc10(void* a1, const char* name, Unk_8012C960* event) asm("func_80130B8C");
    virtual void vfunc9(void* a1, const char* name, Unk_8012C960* event) asm("func_80130BEC");
    virtual void vfunc8(void* a1, const char* name, Unk_8012C960* event) asm("func_80130C4C");
    virtual void vfunc7(void* a1, const char* name, Unk_8012C960* event) asm("func_80130CAC");
    virtual void vfunc6(void* a1, const char* name, Unk_8012C960* event) asm("func_80130D0C");
    virtual void vfunc5(void* a1, const char* name, Unk_8012C960* event) asm("func_80130D6C");
    virtual void vfunc4(void* a1, const char* name, Unk_8012C960* event) asm("func_80130DCC");
    virtual void vfunc3(void* a1, const char* name, Unk_8012C960* event) asm("func_80130E2C");
    virtual void vfunc2(void* a1, const char* name, Unk_8012C960* event) asm("func_80130E8C");
    virtual void vfunc1(void* a1, const char* name, Unk_8012C960* event) asm("func_80130EE0");
    void func_80130F34() asm("func_80130F34");
    void func_80130F98() asm("func_80130F98");
    void func_80131000(s32 binary) asm("func_80131000");
    void func_801310D8(s32 binary) asm("func_801310D8");
    void func_801311B0() asm("func_801311B0");
    void func_80131254(s32 binary) asm("func_80131254");
    s32 func_80131354(const char* name, const char* ext) asm("func_80131354");

    // inline accessors (emitted at the end of tu_F5C80)
    u32 func_8013141C() asm("func_8013141C");
    void func_80131428(GolStringTable* table) asm("func_80131428");
    GolStringTable* func_80131430() asm("func_80131430");
    Unk_80129D10* func_8013143C(const char* name) asm("func_8013143C");
    Unk_80129ED0* func_80131458(u32 i) asm("func_80131458");
    u32 func_80131480() asm("func_80131480");
    u32 func_8013148C() asm("func_8013148C");
    Unk_80004100* func_80131498(u32 i) asm("func_80131498");
    u32 func_801314B0() asm("func_801314B0");
    s32 func_801314BC() asm("func_801314BC");
};
SIZE_ASSERT(Unk_801299F0, 0x228);

#endif
