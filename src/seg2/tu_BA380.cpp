#include "common.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B9300.h"
#include "types/unk_800B8730.h"
#include "types/unk_800B8BC8.h"
#include "types/unk_800EC440.h"
#include "types/game.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8D9F0.h"
#include "src/seg2/tu_8F080.h"
#include "types/unk_800C6CA0.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_BCAA0.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_CA860.h"

inline s32 Unk_800B8730::index(const char* key) {
    char k[16];
    s32 v;
    s32 i;

    k[0] = '\0';
    func_8000D620(k, key, 12);
    v = (s32)func_800CE004(k);
    i = v - 1;
    if (v == 0) {
        i = used;
        refs[i] = 0;
        shared[i] = NULL;
        used++;
        func_800CE10C(k, (void*)(i + 1));
    }
    return i;
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F1FA0);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F21C0);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F23B4);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F252C);

INCLUDE_RODATA("src/seg2/tu_BA380", D_800B86BC);

INCLUDE_RODATA("src/seg2/tu_BA380", D_800B86C0);

INCLUDE_RODATA("src/seg2/tu_BA380", D_800B86C4);

INCLUDE_RODATA("src/seg2/tu_BA380", jtbl_800B86C8);

INCLUDE_RODATA("src/seg2/tu_BA380", D_800B871C);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F2E90);

// Runs every object's vfunc28; an object with a holder within 128 units of the player gets
// func_80101A30.
void Unk_800B8730::vfunc6() {
    Unk_800B8BC8* player = NULL;
    Vec3f playerPos;
    Vec3f* pp = &playerPos;
    pp->z = 0.0f;
    pp->y = 0.0f;
    playerPos.x = 0.0f;
    if (D_80128FD8 != NULL) {
        // The player is a game object; game.h does not say so yet.
        player = (Unk_800B8BC8*)D_80128FD8;
        player->func_800FA30C(pp);
    }
    f32 limit = 16384.0f;
    u32 i = 0;
    Vec3f* cur = pp;
    for (; i < count; i++) {
        Unk_800B8BC8* obj = items[i];
        obj->vfunc28();
        if (!((obj->flags >> 5) & 1)) {
            continue;
        }
        if (player == NULL) {
            continue;
        }
        Vec3f pos = obj->pos;
        f32 dx = playerPos.x - pos.x;
        f32 dy = cur->y - pos.y;
        f32 dz = cur->z - pos.z;
        if (dx * dx + dy * dy + dz * dz < limit) {
            ((Unk_800B9300*)obj)->func_80101A30();
        }
    }
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F30DC);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F31FC);

void Unk_800B8730::func_800F3378(s32 flags) {
    for (u32 i = 0; i < count; i++) {
        items[i]->func_800F92BC(flags);
    }
}

// The sum of func_80100FF0(0x41) over the objects whose holder has value 0x41.
u32 Unk_800B8730::func_800F33E4() {
    u32 total = 0;
    for (u32 i = 0; i < count; i++) {
        Unk_800B8BC8* obj = items[i];
        if (((obj->flags >> 5) & 1) && ((Unk_800B9300*)obj)->func_80101078(0x41) != 0) {
            total += (s8)((Unk_800B9300*)obj)->func_80100FF0(0x41);
        }
    }
    return total;
}

// Objects with a holder that func_800F30DC rejects: func_800FA530, func_800FA3DC, vfunc40.
void Unk_800B8730::func_800F3484() {
    for (u32 i = 0; i < count; i++) {
        Unk_800B8BC8* obj = items[i];
        if (((obj->flags >> 5) & 1) && !func_800F30DC(obj)) {
            obj->func_800FA530();
            obj->func_800FA3DC();
            obj->vfunc40();
        }
    }
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3524);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F35A0);

void Unk_800B8730::func_800F362C(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        Unk_800B8BC8* obj = items[i];
        if ((obj->flags >> 5) & 1) {
            ((Unk_800B9300*)obj)->func_800FB8D0(arg);
        }
    }
}

void Unk_800B8730::func_800F36A4() {
    for (u32 i = 0; i < count;) {
        Unk_800B8BC8* obj = items[i];
        i++;
        if ((obj->flags >> 5) & 1) {
            ((Unk_800B9300*)obj)->func_80100EB8();
        }
    }
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3710);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3774);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3798);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F37FC);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F386C);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F38D0);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3934);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3998);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F39FC);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3A94);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3AF8);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3B5C);

// Drops a reference to an `.ODB` database, freeing it with the last (tu_DE2B0's Unk_800F3CE8 is
// the Unk_800C6CA0 made by func_800F3CE8).
void func_800F3C08(Unk_800B8730* mgr, Unk_800F3CE8* odb) {
    if (odb != NULL && ((Unk_800C6CA0*)odb)->name[0] != '\0') {
        char path[0x18];
        func_8000D5CC(path, ((Unk_800C6CA0*)odb)->name, D_800B871C);
        s32 i = mgr->index(path);
        if (--mgr->refs[i] == 0) {
            ((Unk_800C6CA0*)odb)->func_800F474C();
            delete (Unk_800C6CA0*)odb;
        }
    }
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F3CE8);

#ifdef NON_MATCHING
// Drops a reference to an `.OBB` holder, freeing it with the last.
void Unk_800B8730::func_800F3DFC(Unk_800EC440* obb) {  // differs: path args set in the other order; needs _._12Unk_800EC440
    if (obb != NULL && obb->name[0] != '\0') {
        char path[0x18];
        func_8000D5CC(path, obb->name, D_800B86C0);
        s32 i = index(path);
        if (--refs[i] == 0) {
            obb->func_800EB860();
            delete obb;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BA380", func_800F3DFC);
#endif

// The `.OBB` holder of a name, loaded with the first reference.
Unk_800EC440* Unk_800B8730::func_800F3EE4(const char* name) {
    char path[0x18];
    func_8000D5CC(path, name, D_800B86C0);
    s32 i = index(path);
    if (refs[i] == 0) {
        Unk_800EC440* obb = new Unk_800EC440;
        func_800C5610(obb, name);
        shared[i] = obb;
    }
    refs[i]++;
    return (Unk_800EC440*)shared[i];
}

s32 Unk_800B8730::func_800F3FF0(const char* name) {
    return index(name);
}

void Unk_800B8730::func_800F4078(Unk_800B8BC8* obj) {
    obj->desc->func_800F4880(obj);
    obj->vfunc24();
    delete obj;
}

void Unk_800B8730::func_800F40D4(s32 value) {
    unk4D8 = value;
}

void Unk_800B8730::func_800F40DC() {
}

INCLUDE_ASM("src/seg2/tu_BA380", func_800F40E4);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F41F4);

INCLUDE_ASM("src/seg2/tu_BA380", func_800F42F0);

#ifdef NON_MATCHING
// vfunc27 of every object with flags bits 0 and 8.
void Unk_800B8730::func_800F4400() {  // differs: the ROM keeps flags in a1 and the test in a0 (vfunc27 takes no argument)
    for (u32 i = 0; i < count; i++) {
        Unk_800B8BC8* obj = items[i];
        u32 flags = obj->flags;
        s32 on = FALSE;
        if (flags & 1) {
            on = (flags >> 8) & 1;
        }
        if (on) {
            obj->vfunc27();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BA380", func_800F4400);
#endif

INCLUDE_ASM("src/seg2/tu_BA380", func_800F4484);

void Unk_800B8730::func_800F4524(s32 steps) {
    if (unk4E0 != NULL) {
        unk4E0->vfunc26(steps);
    }
}

// Frees every object and the list.
void Unk_800B8730::func_800F4558() {
    for (u32 i = 0; i < count; i++) {
        func_800F4078(items[i]);
    }
    if (items != NULL) {
        delete[] items;
    }
    vfunc3();
    func_800EB6F0();
}

void Unk_800B8730::func_800F45E8() {
    func_800EB83C();
    Unk_800B48A8::vfunc2(UNK_800B8730_MAX_NAMES);
    used = 0;
}

INCLUDE_RODATA("src/seg2/tu_BA380", D_800B8730);

#ifdef NON_MATCHING
Unk_800B8730::~Unk_800B8730() {  // differs: matches; needs its atlas name (_._12Unk_800B8730)
    D_801286E0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_BA380", func_800F461C);
#endif

#ifdef NON_MATCHING
Unk_800B8730::Unk_800B8730() {  // differs: matches; needs _vt.12Unk_800B8730 (D_800B8730)
    D_801286E0 = this;
    used = 0;
    unk4D4 = 0;
    unk4D8 = 1;
    unk4DC = NULL;
    unk4E0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_BA380", func_800F4648);
#endif

Unk_800B8BC8* Unk_800B8730::func_800F469C() {
    return unk4DC;
}

void* func_800F46A8() {
    return D_801286E0;
}
