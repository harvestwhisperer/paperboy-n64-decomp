#ifndef UNK_8012D0D0_H
#define UNK_8012D0D0_H

// The vtable stays asm (D_8012D0D0) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"

class GolRenderDevice;
class GolFileParser;
class Unk_801216E4;
class Unk_80148174;

// A `.mab` resource of a world (tu_10FA40; vtable D_8012D0D0; the scene's .maf resources,
// Unk_80003AD8): material animation keys (materials by name, with the frame they start on)
// and the tracks (tu_110160) that play ranges of them.
class Unk_8012D0D0 {
  public:
    /* 0x00 */ Unk_801216E4* keys;
    /* 0x04 */ u32 keyCount;
    /* 0x08 */ Unk_80148174* tracks;
    /* 0x0C */ u32 trackCount;
    /* 0x10 */ // vtable

    Unk_8012D0D0() asm("func_80147DA0");
    virtual ~Unk_8012D0D0();                                                              // func_80147D50
    virtual void vfunc2(GolRenderDevice* device, const char* name, s32 useBinaryParser) asm("func_80147710"); // loads `name`
    virtual void vfunc3() asm("func_80147CF8");                                           // frees

    void func_80147864(GolRenderDevice* device, GolFileParser* p) asm("func_80147864");
    void func_801479E4(GolFileParser* p) asm("func_801479E4");
    void func_80147C70(s32 dt) asm("func_80147C70");  // advances every track by `dt`
    u32 func_80147DE0() asm("func_80147DE0");
    Unk_801216E4* func_80147DEC() asm("func_80147DEC");
    Unk_80148174* func_80147DF8(u32 i) asm("func_80147DF8");
    u32 func_80147E10() asm("func_80147E10");
    s32 func_80147E1C() asm("func_80147E1C");
};
SIZE_ASSERT(Unk_8012D0D0, 0x14);

#endif
