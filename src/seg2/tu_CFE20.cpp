#include "common.h"
#include "types/unk_800BA890.h"
#include "types/unk_800F0B74.h"
#include "types/unk_800CBF94.h"
#include "types/game.h"
#include "src/seg2/tu_93D30.h"
#include "src/seg2/tu_CA860.h"

#ifdef NON_MATCHING
// Player flags at 0x254, until Unk_80128FD8 has the field (worker R3).
static inline u32* playerFlags(Unk_80128FD8* player) {
    return (u32*)((u8*)player + 0x254);
}

// The player takes what this object holds (key 0x3A: 1, 10 or a player item); the object then
// plays sound 0xD2 (0xAE for 10) and goes away.
void Unk_800BA890::vfunc59(u8 event) {  // differs: matches; needs the player field Unk_80128FD8::unk254 (R3)
    Unk_80128FD8* player;
    s32 kind;

    if (!(flags & 1)) {
        return;
    }
    player = D_80128FD8;
    kind = (s8)func_80100FF0(0x3A);
    if (kind == 1) {
        if (!func_80101078(0x37)) {
            return;
        }
        if (!player->func_80106DA0((s8)func_80100FF0(0x37))) {
            return;
        }
        vfunc44(0xD2);
        if (event == 0) {
            vfunc38();
        } else {
            func_800FA530();
        }
        *playerFlags(player) |= 0x80000;
    } else if (kind == 10) {
        if (D_8006AB10->unkFE < D_8006AB10->unkFF) {
            D_8006AB10->func_80008EB8(event);
            vfunc44(0xAE);
            vfunc38();
        }
    } else if (player->func_80106EA4(kind)) {
        vfunc44(0xD2);
        if (event == 0) {
            vfunc38();
        } else {
            func_800FA530();
        }
        if (kind == 9) {
            *playerFlags(player) |= 0x100000;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_CFE20", func_80107A40);

// The vtable, which the compiler emits with vfunc59 (the key function).
INCLUDE_RODATA("src/seg2/tu_CFE20", D_800BA890);
asm(".set _vt.12Unk_800BA890, D_800BA890\n");
#endif

Unk_800BA890::~Unk_800BA890() {
}

Unk_800BA890::Unk_800BA890() {
}

void Unk_800BA890::vfunc24() {
    Unk_800B9300::vfunc24();
}

static inline Unk_800CBF94* dispatcher() {
    return D_80127304;
}

// Tells every object of its list it touches (message 0x3B).
void Unk_800BA890::vfunc26(u32 dt) {
    Unk_800B9300::vfunc26(dt);
    if (flags & 1) {
        Unk_800F0B74 it;
        Vec3f a;
        Vec3f b;
        Unk_800B8BC8* obj;

        a.z = 0.0f;
        a.y = 0.0f;
        a.x = 0.0f;
        b.z = 0.0f;
        b.y = 0.0f;
        b.x = 0.0f;
        it.func_800F0A64(list);
        while ((obj = it.func_800F0994()) != NULL) {
            f32 depth;

            if (func_800F7DC0(obj, &depth, &a, &b)) {
                Unk_800CB950 msg(this, obj, 0x3B);

                dispatcher()->func_800CB950(msg, 1);
            }
        }
    }
}

void Unk_800BA890::vfunc57() {
    Unk_800B9300::vfunc57();
}

// The destructor's atlas name; the asm names of the base's and the iterator's destructors.
asm(".globl func_80107C00\n.set func_80107C00, _._12Unk_800BA890\n"
    ".set _._12Unk_800B9300, func_80101DDC\n"
    ".set _._12Unk_800F0B74, func_800F0B50\n");
