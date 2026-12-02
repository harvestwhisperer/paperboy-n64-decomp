#ifndef UNK_80002BC8_H
#define UNK_80002BC8_H

#include "common.h"
#include "types/gol_material.h"
#include "types/gol_name_table.h"

class GolRenderDevice;
struct Unk_80024F30;

// A material of a material set: GolMaterial with a loaded flag (flags bit 0). Known only from
// the local vtable copy D_80002C28 (tu_2F430); its methods are in tu_2F700.
struct Unk_80002C28 : GolMaterial {
    void func_8002EB00() asm("func_8002EB00"); // unloads (empty)
    void func_8002EB08() asm("func_8002EB08"); // loads: unloads first if loaded
};
SIZE_ASSERT(Unk_80002C28, 0x24);

// What a material set copies its materials' settings from (Unk_800BD150::vfunc9): known only
// through that pointer; slot 1 fills in material `index`'s settings.
class Unk_80121E50 {
  public:
    virtual void vfunc1(u32 index, PeacockExport* out) = 0;
};

// seg2 (tu_E9AE0): the base of a material set, a resource on the render device's list 0
// (an Unk_80024F30 node: device at 0xC, next at 0x10). vfunc8 reads a material database
// (".mdb", text or binary), vfunc9 copies the settings from a source, vfunc10 makes `count`
// default materials; func_80121E50 loads every material not loaded yet.
struct Unk_800BD150 : GolNameTable {
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ Unk_80024F30* next;
    /* 0x14 */ Unk_80121E50* source;
    /* 0x18 */ u32 count;

    Unk_800BD150() asm("__12Unk_800BD150");
    virtual ~Unk_800BD150();                                // _._12Unk_800BD150
    void vfunc3() asm("func_80122000");                     // unregisters from the device
    virtual void vfunc4() asm("func_80121FF8");
    virtual void vfunc5() asm("func_80121FF0");
    virtual void vfunc6() = 0;                              // allocates the items
    virtual void vfunc7(u32 index) = 0;                     // loads item i
    virtual void vfunc8(GolRenderDevice* dev, const char* path, s32 binary) asm("func_80121700");
    virtual void vfunc9(GolRenderDevice* dev, Unk_80121E50* source, u32 count) asm("func_8012204C");
    virtual void vfunc10(GolRenderDevice* dev, u32 count) asm("func_80121F68");
    virtual GolMaterial* vfunc11(u32 index) = 0;            // item i

    void func_80121E50() asm("func_80121E50");
    s32 func_80122194() asm("func_80122194");
    GolMaterial* func_801221A0(const char* name) asm("func_801221A0");
    u32 func_801221C8() asm("func_801221C8");
    Unk_80024F30* func_801221D4() asm("func_801221D4");
    void func_801221E0(Unk_80024F30* next) asm("func_801221E0");
};
SIZE_ASSERT(Unk_800BD150, 0x1C);

// A set of `count` materials.
struct Unk_80002BC8 : Unk_800BD150 {
    /* 0x1C */ Unk_80002C28* materials;

    Unk_80002BC8() asm("__12Unk_80002BC8");
    void vfunc3() asm("func_8002E880");               // releases the materials (key function)
    ~Unk_80002BC8();
    void vfunc4() asm("func_8002E928");               // unloads every material
    void vfunc5() asm("func_8002E90C");
    void vfunc6() asm("func_8002E988");
    void vfunc7(u32 index) asm("func_8002E830");
    GolMaterial* vfunc11(u32 index) asm("func_8002E85C");
};
SIZE_ASSERT(Unk_80002BC8, 0x20);

#endif
