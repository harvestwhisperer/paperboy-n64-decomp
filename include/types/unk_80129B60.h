#ifndef UNK_80129B60_H
#define UNK_80129B60_H

// The vtable stays asm (INCLUDE_RODATA in tu_F9800) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_80129AF0.h"

class TiledSurface;

// The image scene element (tu_F9800, vtable D_80129B60, ": Unable to find image"): draws the
// device's tiled texture `imageName`.
class Unk_80129B60 : public Unk_80129AF0 {
  public:
    /* 0x58 */ TiledSurface* image;
    /* 0x5C */ char imageName[8];  // token 0x4D

    Unk_80129B60() asm("func_80131EAC");
    ~Unk_80129B60();  // func_80131E64
    virtual void vfunc8(s32* width, s32* height) asm("func_80131C7C");
    virtual void vfunc9(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY)
        asm("func_80131BC0");

    void func_80131C98() asm("func_80131C98");
    void func_80131CCC(GolRenderDevice* dev) asm("func_80131CCC");
    void func_80131D48(GolFileParser* parser, Unk_801299F0* player, GolRenderDevice* dev)
        asm("func_80131D48");
    void func_80131E44() asm("func_80131E44");
};
SIZE_ASSERT(Unk_80129B60, 0x64);

#endif
