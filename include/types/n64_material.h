#ifndef N64_MATERIAL_H
#define N64_MATERIAL_H

#include "common.h"
#include "types/gol_material.h"

// The N64's material: GolMaterial with a loaded flag (MATERIAL_LOADED). A material set holds an array of
// them, the render context one of its own. Each of those TUs has a local copy of its vtable and
// implicit destructor (D_80002C28, func_8002EAD8; D_80003018, func_80037824).
struct N64Material : GolMaterial {
    void unload(); // unloads (empty)
    void load(); // loads: unloads first if loaded
};
SIZE_ASSERT(N64Material, 0x24);

#endif
