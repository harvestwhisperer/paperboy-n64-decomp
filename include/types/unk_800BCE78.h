#ifndef TYPES_UNK_800BCE78_H
#define TYPES_UNK_800BCE78_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_texture.h"
#include "types/surface/color.h"

class GolRenderDevice;
struct TiledSurface;

// An image database (".idb"): a name table of tiled images, read from a text or binary file
// (vfunc8) and kept in the render device's fourth resource list (GolRenderDevice::unk40,
// func_8002675C/func_80026700). The subclass owns the images: vfunc4 allocates `count` of them
// and vfunc9 returns one (tu_2EBF0's Unk_80002AC8, whose TiledSurfaces are Unk_80002A78).
class Unk_800BCE78 : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ Unk_800BCE78* next; // in the device's list
    /* 0x14 */ u32 count;

    Unk_800BCE78() asm("__12Unk_800BCE78");
    ~Unk_800BCE78();
    void vfunc3() asm("func_8012100C");                     // empties the table, leaves the list
    virtual void vfunc4() = 0;                              // allocates `count` images
    virtual void vfunc5() asm("func_80121004");
    virtual void vfunc6() asm("func_80120FFC");
    virtual void vfunc7(GolRenderDevice* dev, u32 count) asm("func_80121058"); // `count` empty images
    virtual void vfunc8(GolRenderDevice* dev, const char* path, s32 binary) asm("func_80120BF0"); // reads a file
    virtual TiledSurface* vfunc9(u32 index) = 0;            // the image at `index`

    void func_8012110C() asm("func_8012110C");               // loads every image not loaded yet
    s32 func_80121230() asm("func_80121230");
    TiledSurface* func_8012123C(const char* name) asm("func_8012123C");
    u32 func_80121264() asm("func_80121264");
    void func_80121270(u32 index, ColorRGBA* colorKey) asm("func_80121270");
    void func_801212C0(u32 index, u16 texFlags) asm("func_801212C0");
    void func_801212F8(u32 index, GolTexture_Track* name) asm("func_801212F8");
    Unk_800BCE78* func_8012134C() asm("func_8012134C");
    void func_80121358(Unk_800BCE78* next) asm("func_80121358");
};
SIZE_ASSERT(Unk_800BCE78, 0x18);

#endif
