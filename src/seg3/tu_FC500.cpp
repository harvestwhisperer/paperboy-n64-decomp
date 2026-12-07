#include "common.h"
#include "types/unk_801346BC.h"
#include "types/unk_8013419C.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_FC500.h"

// Unk_8013419C's constructor and destructor are still under their placeholders (tu_FC110).
asm(".set __12Unk_8013419C, func_8013419C\n.set _._12Unk_8013419C, func_80134158");

static inline Unk_8013419C* fadeAt(Unk_801346BC* pool, u32 i) {
    return (Unk_8013419C*)(i * sizeof(Unk_8013419C) + (u32)pool->fades);
}

static inline void clear(Unk_801346BC* pool) {
    if (pool->fades != NULL) {
        for (u32 i = 0; i < pool->count; i++) {
            pool->fades[i].func_8013413C();
        }
        delete[] pool->fades;
        pool->fades = NULL;
    }
    pool->count = 0;
}

// Makes room for `count` fades (on the module's heap), dropping the old ones.
void Unk_801346BC::func_801341D0(u32 count) {
    if (fades != NULL) {
        clear(this);
    }
    if (count != 0) {
        func_8004B3BC(D_801481C0);
        fades = new Unk_8013419C[count];
        func_8004B390();
        if (fades == NULL) {
            __assert("", 0, 0, 0);
        }
        this->count = count;
    }
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x80, 0x00, 0x00");
#else
RODATA_JUNK("0x0B, 0x38, 0xE8");
#endif

void func_8013432C(s32 heap) {
    D_801481C0 = heap;
}

void Unk_801346BC::func_80134338() {
    for (u32 i = 0; i < count; i++) {
        Unk_8013419C* fade = fadeAt(this, i);
        if (fade->flags & 1) {
            fade->func_801340B8();
        }
    }
}

void Unk_801346BC::func_801343A8(GolRenderDevice* dev) {
    for (u32 i = 0; i < count; i++) {
        Unk_8013419C* fade = fadeAt(this, i);
        if (fade->flags & 1) {
            fade->func_80133DE0(dev);
        }
    }
}

void Unk_801346BC::func_80134428(u32 dt) {
    for (u32 i = 0; i < count; i++) {
        Unk_8013419C* fade = fadeAt(this, i);
        if (fade->flags & 1) {
            fade->func_80134044(dt);
        }
    }
}

s32 Unk_801346BC::func_801344A8() {
    for (u32 i = 0; i < count; i++) {
        Unk_8013419C* fade = fadeAt(this, i);
        if (fade->flags & 1) {
            return TRUE;
        }
    }
    return FALSE;
}

void Unk_801346BC::func_801344F0(Unk_8013419C* fade) {
    if (fade->flags & 1) {
        fade->func_801340B8();
    }
}

// Starts a fade in the first free slot; NULL when all are running.
Unk_8013419C* Unk_801346BC::func_80134520(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera) {
    u32 i;

    for (i = 0; i < count; i++) {
        Unk_8013419C* fade = fadeAt(this, i);
        if (!(fade->flags & 1)) {
            break;
        }
    }
    if (i == count) {
        return NULL;
    }
    fades[i].func_801340E0(duration, fadeIn, material, camera);
    return &fades[i];
}

void Unk_801346BC::func_801345B8() {
    clear(this);
}

#ifdef NON_MATCHING
Unk_801346BC::~Unk_801346BC() {  // differs: matches; needs its atlas name (_._12Unk_801346BC)
    func_801345B8();
}
#else
INCLUDE_ASM("src/seg3/tu_FC500", func_80134678);
#endif

#ifdef NON_MATCHING
Unk_801346BC::Unk_801346BC() {  // differs: matches; needs its atlas name (__12Unk_801346BC)
    fades = NULL;
    count = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FC500", func_801346BC);
#endif
