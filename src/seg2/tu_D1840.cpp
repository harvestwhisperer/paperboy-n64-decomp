#include "common.h"
#include "types/unk_800BB4B0.h"
#include "types/unk_800B9300.h"
#include "types/unk_800EFF10.h"
#include "types/game.h"
#include "src/seg2/tu_B78F0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_D1840.h"

INCLUDE_ASM("src/seg2/tu_D1840", func_80109460);

INCLUDE_ASM("src/seg2/tu_D1840", func_801096A4);

INCLUDE_ASM("src/seg2/tu_D1840", func_80109894);

// Sets the kind and object; the start (and 0x7C) is where the object is.
void Unk_800BB4B0::vfunc1(s32 kind, Unk_800B9300* obj) {
    Unk_800BB200::vfunc1(kind, obj);
    unk6C = 0;
    start = this->obj->pos;
    unk7C = this->obj->pos;
    unk94 = 0;
}

INCLUDE_ASM("src/seg2/tu_D1840", func_8010CB68);

// The vtable stays asm (the header's #pragma interface keeps the compiler from emitting it), so
// it precedes the constructor's literals as in the ROM.
INCLUDE_RODATA("src/seg2/tu_D1840", D_800BB4B0);
asm(".set _vt.12Unk_800BB4B0, D_800BB4B0\n");

Unk_800BB4B0::~Unk_800BB4B0() {
}

#ifdef NON_MATCHING
Unk_800BB4B0::Unk_800BB4B0() {  // differs: the player is loaded before the float literals
    Unk_80128FD8* player;

    kind = 0x3A;
    timer = 0x294;
    obj = NULL;
    unk1C = 0;
    unkA0 = 1000;
    player = D_80128FD8;
    probes[0] = &player->unk260;
    probes[1] = &player->unk2CC;
    probes[2] = &player->unk338;
    probes2[0] = probes[3] = &player->unk3A4;
    unk34 = 12.0f;
    unk38 = 60.0f;
    probes2[1] = probes[4] = &player->unk410;
    probes2[2] = probes[5] = &player->unk47C;
}
#else
INCLUDE_ASM("src/seg2/tu_D1840", func_8010CD58);
#endif

// Restarts the timer (and vfunc6) unless it ran out or the player is busy (func_80106110);
// TRUE if restarted.
s32 Unk_800BB4B0::func_8010CE08() {
    if (timer < 0x294 && !((Unk_80128FD8*)obj)->func_80106110()) {
        timer = 0x294;
        unk3C = 1;
        vfunc6();
        return 1;
    }
    timer = 0;
    return 0;
}

s32 func_8010CE7C(Vec3f* pos, TriData* tri) {
    Vec3f to;
    Vec3f from;
    Vec3f hit;

    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z + 10.0f;
    to.x = pos->x;
    to.y = pos->y;
    to.z = pos->z - 10.0f;
    if (D_801286B0->func_800EFC40(&from, &to, tri, &hit)) {
        if (pos->z < hit.z) {
            pos->x = hit.x;
            pos->y = hit.y;
            pos->z = hit.z;
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 Unk_800BB4B0::func_8010CF3C() {
    return unk94;
}

void Unk_800BB4B0::func_8010CF48(Vec3f* out) {
    *out = unk88;
}

void Unk_800BB4B0::func_8010CF68(Vec3f* out) {
    *out = unk7C;
}

// The destructor's atlas name.
asm(".globl func_8010CD34\n.set func_8010CD34, _._12Unk_800BB4B0\n");
