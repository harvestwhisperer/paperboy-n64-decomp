#include "common.h"
#include "types/unk_800BB930.h"
#include "types/unk_800B9300.h"
#include "types/unk_80113994.h"

#ifdef NON_MATCHING
// Takes the orientation, speed (key 0x32), height (key 0x28), rate (key 0x33) and the centre:
// the object's sphere `unk10C` (0 for -1) and its radius, else its home position, radius 20.
void Unk_800BB930::vfunc3() {  // differs: unverified draft
    Vec3f dir;
    Unk_80113994* sphere;
    s32 index;

    obj->vfunc30(&dir, &up);
    speed = (s8)obj->func_80100FF0(0x32);
    unk1C = 0;
    if (!obj->func_80101078(0x28)) {
        height = 0.0f;
    } else {
        height = (s8)obj->func_80100FF0(0x28);
    }
    if (obj->func_80101078(0x33)) {
        rate = (s8)obj->func_80100FF0(0x33) * 0.19634955f;
    } else {
        rate = 6.2831855f;
    }
    if (obj->func_800F9ECC()) {
        index = obj->unk10C;
        if (index == -1) {
            index = 0;
        }
        obj->func_800F9550(index)->func_801137C0(&center);
        radius = obj->func_800F9550(index)->radius;
    } else {
        center = obj->homePos;
        radius = 20.0f;
    }
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    unk2C = 0;
    probe.func_800EFE30();
}
#else
INCLUDE_ASM("src/seg2/tu_D7A70", func_8010F690);
#endif

INCLUDE_RODATA("src/seg2/tu_D7A70", D_800BB8EC);

INCLUDE_ASM("src/seg2/tu_D7A70", func_8010F880);

// The vtable stays asm while its key function (vfunc3) is.
INCLUDE_RODATA("src/seg2/tu_D7A70", D_800BB930);
asm(".set _vt.12Unk_800BB930, D_800BB930\n");

Unk_800BB930::~Unk_800BB930() {
}

Unk_800BB930::Unk_800BB930() {
    kind = 0x30;
    obj = NULL;
}

// The destructor's atlas name.
asm(".globl func_80110154\n.set func_80110154, _._12Unk_800BB930\n");
