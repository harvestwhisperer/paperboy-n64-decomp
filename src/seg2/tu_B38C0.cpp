#include "common.h"
#include "types/unk_800B85A8.h"
#include "types/unk_800B8BC8.h"
#include "types/unk_800EC440.h"
#include "types/unk_800EC514.h"
#include "types/unk_800EB370.h"
#include "types/unk_800CFC7C.h"
#include "types/unk_800F097C.h"
#include "types/unk_80113180.h"
#include "types/unk_80113994.h"
#include "types/unk_800F7678.h"
#include "types/gol_world_entity.h"
#include "types/game.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_9C470.h"
#include "src/seg2/tu_B31D0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_DDF60.h"

INCLUDE_RODATA("src/seg2/tu_B38C0", D_800B85A0);

// Grows the object array by 20 slots.
void Unk_800B85A8::func_800EB4E0() {
    Unk_800B8BC8** grown = new Unk_800B8BC8*[capacity + 20];
    if (capacity != 0) {
        for (u32 i = 0; i < capacity; i++) {
            grown[i] = items[i];
        }
        if (items != NULL) {
            delete[] items;
        }
    }
    items = grown;
    capacity += 20;
}

// Every object but the first: vfunc37.
void Unk_800B85A8::func_800EB57C() {
    for (u32 i = 1; i < count; i++) {
        items[i]->vfunc37();
    }
}

// Every object but the first: vfunc36.
void Unk_800B85A8::func_800EB5F0() {
    for (u32 i = 1; i < count; i++) {
        items[i]->vfunc36();
    }
}

INCLUDE_RODATA("src/seg2/tu_B38C0", D_800B85A8);

#ifdef NON_MATCHING
Unk_800B85A8::~Unk_800B85A8() {  // differs: matches; needs its atlas name (_._12Unk_800B85A8)
}
#else
INCLUDE_ASM("src/seg2/tu_B38C0", func_800EB664);
#endif

#ifdef NON_MATCHING
Unk_800B85A8::Unk_800B85A8() {  // differs: matches; needs _vt.12Unk_800B85A8 (D_800B85A8)
    items = NULL;
    capacity = 0;
    count = 0;
    unk18 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B38C0", func_800EB688);
#endif

Unk_800B8BC8* Unk_800B85A8::func_800EB6CC(u32 i) {
    return items[i];
}

u32 Unk_800B85A8::func_800EB6E4() {
    return count;
}

void Unk_800B85A8::func_800EB6F0() {
    unk18 = NULL;
    count = 0;
    capacity = 0;
}

void Unk_800B85A8::vfunc5() {
}

void Unk_800B85A8::func_800EB708() {
}

// Every object: vfunc41(arg, 1/6).
void Unk_800B85A8::func_800EB710(s32 arg) {
    for (u32 i = 0; i < count; i++) {
        items[i]->vfunc41(arg, 1.0f / 6.0f);
    }
}

// Whether a sphere at `pos` touches one of radius 75 around the player.
s32 Unk_800B85A8::func_800EB794(Vec3f* pos, f32 radius) {
    Vec3f playerPos;
    GolWorldEntity player;
    // The player (D_80128FD8) is a GolWorldEntity at offset 0; game.h does not say so yet.
    ((GolWorldEntity*)D_80128FD8)->func_80122414(&playerPos);
    player.func_80122354(&playerPos);
    player.func_80122330(75.0f);
    GolWorldEntity sphere;
    sphere.func_80122354(pos);
    sphere.func_80122330(radius);
    return player.vfunc7(&sphere);
}

void Unk_800B85A8::func_800EB834() {
}

void Unk_800B85A8::func_800EB83C() {
    unk18 = D_801294E0;
    unk1C = D_80127670;
}

void Unk_800B85A8::vfunc6() {
}

#ifdef NON_MATCHING
// Frees every array (the script arrays belong to the cache) and zeroes the counts.
void Unk_800EC440::func_800EB860() {  // differs: matches; element destructors need atlas names
    if (unk18 != NULL) {
        unk18->func_800F7A74();
        delete unk18;
    }
    scriptsA = NULL;
    countA = 0;
    if (unk8 != NULL) {
        for (u32 i = 0; i < count8; i++) {
            unk8[i].func_800EC528();
        }
        delete[] unk8;
    }
    unk8 = NULL;
    count8 = 0;
    if (unk2C != NULL) {
        delete[] unk2C;
    }
    unk2C = NULL;
    count2C = 0;
    scriptsB = NULL;
    countB = 0;
    if (unk54 != NULL) {
        delete[] unk54;
        unk54 = NULL;
    }
    if (count1C != 0) {
        if (unk1C != NULL) {
            delete[] unk1C;
        }
        if (unk20 != NULL) {
            delete[] unk20;
        }
        count1C = 0;
    }
    if (unk28 != NULL) {
        delete[] unk28;
    }
    unk28 = NULL;
    count28 = 0;
    for (u32 i = 0; i < countC; i++) {
        unkC[i].func_800F0920();
    }
    if (unkC != NULL) {
        delete[] unkC;
    }
    unkC = NULL;
    countC = 0;
    if (unk10 != NULL) {
        delete[] unk10;
    }
    unk10 = NULL;
    count10 = 0;
    if (unk14 != NULL) {
        for (u32 i = 0; i < count14; i++) {
            unk14[i].func_80113960();
        }
        delete[] unk14;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B38C0", func_800EB860);
#endif

// The array setters below allocate from seg3's heap while it is free (D_801258DC), else from
// the current heap.
void Unk_800EC440::func_800EBB70(u32 count) {
    count14 = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk14 = new Unk_80113994[count];
            func_8004B390();
        }
        if (unk14 == NULL) {
            unk14 = new Unk_80113994[count];
        }
    }
}

void Unk_800EC440::func_800EBC78() {
    if (D_801258DC != 0) {
        func_8004B3BC(D_801258DC);
        unk18 = new Unk_800F7A64;
        func_8004B390();
    }
    if (unk18 == NULL) {
        unk18 = new Unk_800F7A64;
    }
}

void Unk_800EC440::func_800EBCE4(u32 count) {
    count28 = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk28 = new Unk_800CFC7C[count];
            func_8004B390();
        }
        if (unk28 == NULL) {
            unk28 = new Unk_800CFC7C[count];
        }
    }
}

void Unk_800EC440::func_800EBDEC(u32 count) {
    countB = count;
    if (count != 0) {
        scriptsB = D_80128690->func_800EB098(name, count);
    }
}

void Unk_800EC440::func_800EBE2C(u32 count) {
    count10 = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk10 = new Unk_80113180[count];
            func_8004B390();
        }
        if (unk10 == NULL) {
            unk10 = new Unk_80113180[count];
        }
    }
}

void Unk_800EC440::func_800EBF34(u32 count) {
    countC = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unkC = new Unk_800F097C[count];
            func_8004B390();
        }
        if (unkC == NULL) {
            unkC = new Unk_800F097C[count];
        }
    }
}

void Unk_800EC440::func_800EC03C(u32 count) {
    count2C = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk2C = new u8[count];
            func_8004B390();
        }
        if (unk2C == NULL) {
            unk2C = new u8[count];
        }
    }
}

void Unk_800EC440::func_800EC0B0(u32 count) {
    count8 = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk8 = new Unk_800EC514[count];
            func_8004B390();
        }
        if (unk8 == NULL) {
            unk8 = new Unk_800EC514[count];
        }
    }
}

void Unk_800EC440::func_800EC1B8(u32 count) {
    countA = count;
    if (count != 0) {
        scriptsA = D_80128690->func_800EB19C(name, count);
    }
}

void Unk_800EC440::func_800EC1F8(u32 count) {
    count1C = count;
    if (count != 0) {
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk20 = new s32[count];
            func_8004B390();
        }
        if (unk20 == NULL) {
            unk20 = new s32[count];
        }
        if (D_801258DC != 0) {
            func_8004B3BC(D_801258DC);
            unk1C = new s32[count];
            func_8004B390();
        }
        if (unk1C == NULL) {
            unk1C = new s32[count];
        }
    }
}

Unk_800F097C* Unk_800EC440::func_800EC2B0(s32 i) {
    return &unkC[i];
}

s32 Unk_800EC440::func_800EC2C8(s32 i) {
    return unk1C[i];
}

s32 Unk_800EC440::func_800EC2E0(s32 i) {
    return unk20[i];
}

Unk_80113994* Unk_800EC440::func_800EC2F8(s32 i) {
    return &unk14[i];
}

Unk_80113180* Unk_800EC440::func_800EC310(s32 i) {
    return &unk10[i];
}

s32 Unk_800EC440::func_800EC328(s32 i) {
    if (unk8 != NULL) {
        return unk8[i].unk8;
    }
    return 0x27;
}

s32 Unk_800EC440::func_800EC354(s32 value) {
    return unk18->func_800F7AAC(value);
}

s32 Unk_800EC440::func_800EC374(s32 value) {
    return (u8)unk18->func_800F7AE8(value);
}

s32 Unk_800EC440::func_800EC398(s32 i) {
    return unk8[i].unk0;
}

Unk_800EC514* Unk_800EC440::func_800EC3B8(s32 i) {
    return &unk8[i];
}

Unk_800EAEE4* Unk_800EC440::func_800EC3D0(s32 i) {
    return &scriptsB[i];
}

// The script of a token, NULL if none.
Unk_800EAEE4* Unk_800EC440::func_800EC3E0(s32 token) {
    Unk_800EAEE4* script = scriptsA;
    u32 i = 0;
    while (i < countA) {
        s32 t = script->unk0;
        i++;
        if (t == token) {
            return script;
        }
        script++;
    }
    return NULL;
}

#ifdef NON_MATCHING
Unk_800EC440::~Unk_800EC440() {  // differs: matches; needs its atlas name (_._12Unk_800EC440)
}
#else
INCLUDE_ASM("src/seg2/tu_B38C0", func_800EC41C);
#endif

Unk_800EC440::Unk_800EC440() {
    scriptsA = NULL;
    scriptsB = NULL;
    unk8 = NULL;
    unkC = NULL;
    unk10 = NULL;
    unk14 = NULL;
    unk18 = NULL;
    unk1C = NULL;
    unk20 = NULL;
    count28 = 0;
    unk28 = NULL;
    unk2C = NULL;
    countA = 0;
    countB = 0;
    count8 = 0;
    count1C = 0;
    count2C = 0;
    countC = 0;
    count10 = 0;
    count14 = 0;
    unk50 = 0;
    unk54 = NULL;
}

Unk_800EAEE4* Unk_800EC440::func_800EC4A0(s32 i) {
    return &scriptsA[i];
}

void Unk_800EC440::func_800EC4B0(Unk_800EAEE4* a, Unk_800EC514* b, u32 countA, u32 count8) {
    scriptsA = a;
    unk8 = b;
    this->countA = countA;
    this->count8 = count8;
}

void Unk_800EC440::func_800EC4C8(const char* name) {
    func_8000D2FC(this->name, name);
}
