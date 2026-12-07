#include "common.h"
#include "types/unk_80129ED0.h"
#include "types/unk_80135CAC.h"
#include "types/unk_800400C0.h"
#include "types/gol_bin_parser.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_FD0A0.h"

// "", ".emb" (func_80134D70's literals).
INCLUDE_RODATA("src/seg3/tu_FD0A0", D_80129E10);

#ifdef NON_MATCHING
// Loads the set: `count` emitters (particle systems from `platform`), and the descriptions of the
// `.emb` file `path` (binary or text).
void Unk_80129ED0::func_80134D70(u32 count, Unk_80003278* platform, GolRenderDevice* dev, Unk_8012D0D0* maf,
                                 const char* path, s32 binary) {
    // differs: matches; compiled, it makes the parser's local vtable copy, which the compiler
    // puts after this class's vtable (a stub until its destructor has its name)
    GolFileParser* parser;
    u32 i;

    if (descs != NULL) {
        vfunc3();
    }
    emitterCount = count;
    func_8004B3BC(D_801481D0);
    emitters = new Unk_80134CFC[emitterCount];
    func_8004B390();
    if (emitters == NULL) {
        __assert("", 0, 0, 0);
    }
    if (binary) {
        parser = new GolBinParser;
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
        parser->setExtension(".emb");
    } else {
        parser = new Unk_80129E20;
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    parser->selectDriver(path);
    parser->expectToken(0x27);
    descCount = parser->beginArray();
    if (descCount != 0) {
        func_8004B3BC(D_801481D0);
        descs = new Unk_80135CAC[descCount];
        func_8004B390();
        if (descs == NULL) {
            __assert("", 0, 0, 0);
        }
        GolNameTable::vfunc2(descCount);
        for (i = 0; i < descCount; i++) {
            descs[i].func_80135800(maf, dev, parser, this);
        }
        parser->expectToken(6);
    }
    parser->close();
    delete parser;
    for (i = 0; i < emitterCount; i++) {
        emitters[i].func_80134C0C(platform, dev);
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FD0A0", func_80134D70);
#endif

// The local copy of the text parser's vtable (Unk_80129E20).
INCLUDE_RODATA("src/seg3/tu_FD0A0", D_80129E20);

// Starts the description `name` on a free emitter, else on the one running the description of
// lowest priority (if lower than this one's), at `pos` and turned to `forward`/`up` when given.
// Returns the slot holding the emitter when the effect runs until stopped, else NULL.
#ifdef NON_MATCHING
Unk_80134D5C* Unk_80129ED0::func_80135090(const char* name, Vec3f* pos, Vec3f* forward, Vec3f* up) {
    // differs: the slot search loop is rotated and the slot's address is hoisted out of the
    // emitter loop (one more saved register)
    Unk_80134CFC* victim = NULL;
    u32 minPriority = 0xFF;
    Unk_80135CAC* desc = (Unk_80135CAC*)findByName(name);
    u32 s;
    u32 i;

    for (s = 0; s < UNK_80129ED0_SLOTS; s++) {
        if (!(slots[s].flags & 1)) {
            break;
        }
    }
    if (s == UNK_80129ED0_SLOTS) {
        return NULL;
    }
    for (i = 0; i < emitterCount; i++) {
        Unk_80134CFC* e = (Unk_80134CFC*)(i * sizeof(Unk_80134CFC) + (u32)emitters);
        if (!(e->particles.flags & 2)) {
            e->func_80134834(desc);
            if (forward != NULL && up != NULL) {
                emitters[i].func_801346D0(forward, up);
            }
            if (pos != NULL) {
                emitters[i].func_80134BA4(pos);
            }
            if (desc->duration != -1) {
                return NULL;
            }
            slots[s].flags |= 1;
            slots[s].emitter = &emitters[i];
            emitters[i].slot = &slots[s];
            return &slots[s];
        }
        if (e->desc == NULL) {
            minPriority = 0;
            victim = e;
        } else if (minPriority >= e->desc->priority) {
            minPriority = e->desc->priority;
            victim = e;
        }
    }
    if (minPriority >= desc->priority) {
        return NULL;
    }
    if (victim->slot != NULL) {
        victim->slot->emitter = NULL;
    }
    victim->func_80134B24();
    victim->func_80134834(desc);
    if (forward != NULL && up != NULL) {
        victim->func_801346D0(forward, up);
    }
    if (pos != NULL) {
        victim->func_80134BA4(pos);
    }
    if (desc->duration != -1) {
        return NULL;
    }
    slots[s].flags |= 1;
    slots[s].emitter = victim;
    victim->slot = &slots[s];
    return &slots[s];
}
#else
INCLUDE_ASM("src/seg3/tu_FD0A0", func_80135090);
#endif

void func_80135300(s32 heap) {
    D_801481D0 = heap;
}

// Draws the running emitters.
void Unk_80129ED0::func_8013530C(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        Unk_80134CFC* e = (Unk_80134CFC*)(i * sizeof(Unk_80134CFC) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->func_80134AD0(dev);
        }
    }
}

void Unk_80129ED0::func_8013538C(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        Unk_80134CFC* e = (Unk_80134CFC*)(i * sizeof(Unk_80134CFC) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->func_80134AEC(dev);
        }
    }
}

// Advances the running emitters by `dt` ms.
void Unk_80129ED0::func_8013540C(s32 dt) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        Unk_80134CFC* e = (Unk_80134CFC*)(i * sizeof(Unk_80134CFC) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->func_80134910(dt);
        }
    }
}

// Stops every running emitter.
void Unk_80129ED0::func_8013548C() {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        Unk_80134CFC* e = (Unk_80134CFC*)(i * sizeof(Unk_80134CFC) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->func_80134B24();
        }
    }
}

// Ends the effect a slot holds (its particles finish) and frees the slot.
void Unk_80129ED0::func_801354FC(Unk_80134D5C* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->func_80134AF4();
    }
    slot->emitter = NULL;
    slot->flags &= ~1;
}

// Stops the effect a slot holds and frees the slot.
void Unk_80129ED0::func_80135540(Unk_80134D5C* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->func_80134B24();
    }
    slot->emitter = NULL;
    slot->flags &= ~1;
}

s32 Unk_80129ED0::func_80135584(const char* name) {
    return findByName(name) != NULL;
}

Unk_80134CFC* Unk_80129ED0::func_801355A4(u32 index) {
    return &emitters[index];
}

#ifdef NON_MATCHING
// Frees the descriptions and emitters.
void Unk_80129ED0::vfunc3() {  // differs: matches; delete[] needs _._12Unk_80135CAC and _._12Unk_80134CFC
    if (entries != NULL) {
        GolNameTable::vfunc3();
    }
    if (descs != NULL) {
        delete[] descs;
        descs = NULL;
    }
    if (emitters != NULL) {
        delete[] emitters;
        emitters = NULL;
    }
    descCount = 0;
    emitterCount = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FD0A0", func_801355C4);
#endif

INCLUDE_RODATA("src/seg3/tu_FD0A0", D_80129ED0);

#ifdef NON_MATCHING
Unk_80129ED0::~Unk_80129ED0() {  // differs: matches; needs its atlas name (_._12Unk_80129ED0)
    Unk_80129ED0::vfunc3();
}
#else
INCLUDE_ASM("src/seg3/tu_FD0A0", func_801356B0);
#endif

#ifdef NON_MATCHING
Unk_80129ED0::Unk_80129ED0() {  // differs: matches; needs its atlas name (__12Unk_80129ED0)
    emitters = NULL;
    descs = NULL;
    descCount = 0;
    emitterCount = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FD0A0", func_80135734);
#endif

// The compiler's local destructor of the text parser (_._12Unk_80129E20), behind its vtable copy.
INCLUDE_ASM("src/seg3/tu_FD0A0", func_801357B0);

s32 Unk_80129ED0::func_801357CC() {
    return D_801481D0;
}

s32 Unk_80129ED0::func_801357DC() {
    return descs != NULL;
}

u32 Unk_80129ED0::func_801357E8() {
    return emitterCount;
}

u32 Unk_80129ED0::func_801357F4() {
    return descCount;
}
