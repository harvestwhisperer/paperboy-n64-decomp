#ifndef UNK_800BC3F0_H
#define UNK_800BC3F0_H

#include "common.h"
#include "types/gol_name_table.h"

class GolRenderDevice;
class Unk_80003278;
class Unk_800BC580;
struct Unk_800C79C0;

// The world-object factory (D_801294E0): makes the Unk_800BC580 subclass of each kind of
// object and loads it from its description.
class Unk_800BC3F0 : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ Unk_80003278* factory;
    /* 0x14 */ s32 binary;

    Unk_800BC3F0();
    virtual ~Unk_800BC3F0();

    void func_80115B80(Unk_800BC580* obj) asm("func_80115B80"); // deletes obj
    Unk_800BC580* func_80115C20(Unk_800C79C0* desc, u8 variant) asm("func_80115C20"); // Unk_800BC640
    Unk_800BC580* func_80115C98(Unk_800C79C0* desc, u8 variant) asm("func_80115C98"); // Unk_800BC4E0
    Unk_800BC580* func_80115D10(Unk_800C79C0* desc, u8 variant) asm("func_80115D10"); // Unk_800BC330
    Unk_800BC580* func_80115D88(Unk_800C79C0* desc, u8 variant) asm("func_80115D88"); // Unk_800BC418
    Unk_800BC580* func_80115E00(Unk_800C79C0* desc, u8 variant) asm("func_80115E00"); // Unk_800BC480
    void func_80115E78() asm("func_80115E78");
    void func_80115E84() asm("func_80115E84");
    static Unk_800BC3F0* func_80115EC0() asm("func_80115EC0");
};
SIZE_ASSERT(Unk_800BC3F0, 0x18);

#endif
