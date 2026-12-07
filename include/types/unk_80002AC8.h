#ifndef UNK_80002AC8_H
#define UNK_80002AC8_H

#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/surface/tiled_surface.h"

// A set of tiled textures (tu_2DC10's Unk_80002A78), one of the render device's resource lists
// (Unk_80024F30). The seg2 base (vtable _vt.12Unk_800BCE78, tu_E8FD0) is only partly modelled by
// Unk_80024F30: it also owns `count`, slot 3 is func_8012100C and slots 7/8 are defined
// (func_80121058, func_80120BF0); the overrides below with those labels stand in for them.
struct Unk_80002AC8 : Unk_80024F30 {
    /* 0x14 */ u32 count;
    /* 0x18 */ Unk_80002A78* textures;

    Unk_80002AC8();
    void vfunc3() asm("func_8002E0C0");             // releases the textures (the key function)
    ~Unk_80002AC8();
    void vfunc4() asm("func_8002E154");             // allocates them
    UNK vfunc5() asm("func_8002E018");              // resets the loaded ones (returns nothing)
    UNK vfunc6() asm("func_8002DFFC");
    UNK vfunc7() asm("func_80121058");              // the base's: (device, count)
    void vfunc8(GolRenderDevice* device, const char* path, s32 binary) asm("func_80120BF0"); // the base's
    virtual Unk_80002A78* vfunc9(u32 index) asm("func_8002E0A0");
};
SIZE_ASSERT(Unk_80002AC8, 0x1C);

#endif
