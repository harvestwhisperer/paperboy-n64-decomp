#include "common.h"
#include "types/particle_effect_set.h"
#include "types/emitter_desc.h"
#include "types/gol_text_parser.h"
#include "types/gol_bin_parser.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/particle_effect_set.h"

// "", ".emb" (load's literals).
INCLUDE_RODATA("src/seg3/particle_effect_set", D_80129E10);

#ifdef NON_MATCHING
// Loads the set: `count` emitters (particle systems from `platform`), and the descriptions of the
// `.emb` file `path` (binary or text).
void ParticleEffectSet::load(u32 count, N64Platform* platform, GolRenderDevice* dev, MaterialAnim* maf,
                                 const char* path, s32 binary) {
    // differs: matches; compiled, it makes the parser's local vtable copy, which the compiler
    // puts after this class's vtable (a stub until its destructor has its name)
    GolFileParser* parser;
    u32 i;

    if (descs != NULL) {
        clear();
    }
    emitterCount = count;
    Heap_PushId(gParticleEffectSetHeapId);
    emitters = new ParticleEmitter[emitterCount];
    Heap_PopId();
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
        parser = new EmbTextParser;
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    parser->selectDriver(path);
    parser->expectToken(0x27);
    descCount = parser->beginArray();
    if (descCount != 0) {
        Heap_PushId(gParticleEffectSetHeapId);
        descs = new EmitterDesc[descCount];
        Heap_PopId();
        if (descs == NULL) {
            __assert("", 0, 0, 0);
        }
        GolNameTable::init(descCount);
        for (i = 0; i < descCount; i++) {
            descs[i].parse(maf, dev, parser, this);
        }
        parser->expectToken(6);
    }
    parser->close();
    delete parser;
    for (i = 0; i < emitterCount; i++) {
        emitters[i].setup(platform, dev);
    }
}
#else
INCLUDE_ASM("src/seg3/particle_effect_set", load__17ParticleEffectSetUlP11N64PlatformP15GolRenderDeviceP12MaterialAnimPCcl);
#endif

// The local copy of the text parser's vtable (EmbTextParser).
INCLUDE_RODATA("src/seg3/particle_effect_set", D_80129E20);

// Starts the description `name` on a free emitter, else on the one running the description of
// lowest priority (if lower than this one's), at `pos` and turned to `forward`/`up` when given.
// Returns the slot holding the emitter when the effect runs until stopped, else NULL.
#ifdef NON_MATCHING
EmitterSlot* ParticleEffectSet::startEffect(const char* name, Vec3f* pos, Vec3f* forward, Vec3f* up) {
    // differs: the slot search loop is rotated and the slot's address is hoisted out of the
    // emitter loop (one more saved register)
    ParticleEmitter* victim = NULL;
    u32 minPriority = 0xFF;
    EmitterDesc* desc = (EmitterDesc*)findByName(name);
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
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (!(e->particles.flags & 2)) {
            e->start(desc);
            if (forward != NULL && up != NULL) {
                emitters[i].orient(forward, up);
            }
            if (pos != NULL) {
                emitters[i].setPosition(pos);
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
    victim->kill();
    victim->start(desc);
    if (forward != NULL && up != NULL) {
        victim->orient(forward, up);
    }
    if (pos != NULL) {
        victim->setPosition(pos);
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
INCLUDE_ASM("src/seg3/particle_effect_set", startEffect__17ParticleEffectSetPCcP5Vec3fN22);
#endif

void ParticleEffectSet_SetHeapId(s32 heap) {
    gParticleEffectSetHeapId = heap;
}

// Draws the running emitters.
void ParticleEffectSet::draw(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->draw(dev);
        }
    }
}

void ParticleEffectSet::drawLate(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->drawLate(dev);
        }
    }
}

// Advances the running emitters by `dt` ms.
void ParticleEffectSet::update(s32 dt) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->update(dt);
        }
    }
}

// Stops every running emitter.
void ParticleEffectSet::stopAll() {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & 2) {
            e->kill();
        }
    }
}

// Ends the effect a slot holds (its particles finish) and frees the slot.
void ParticleEffectSet::endEffect(EmitterSlot* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->finish();
    }
    slot->emitter = NULL;
    slot->flags &= ~1;
}

// Stops the effect a slot holds and frees the slot.
void ParticleEffectSet::stopEffect(EmitterSlot* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->kill();
    }
    slot->emitter = NULL;
    slot->flags &= ~1;
}

s32 ParticleEffectSet::hasEffect(const char* name) {
    return findByName(name) != NULL;
}

ParticleEmitter* ParticleEffectSet::getEmitter(u32 index) {
    return &emitters[index];
}

// Frees the descriptions and emitters.
void ParticleEffectSet::clear() {
    if (entries != NULL) {
        GolNameTable::clear();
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

INCLUDE_RODATA("src/seg3/particle_effect_set", _vt.17ParticleEffectSet);

ParticleEffectSet::~ParticleEffectSet() {
    ParticleEffectSet::clear();
}

ParticleEffectSet::ParticleEffectSet() {
    emitters = NULL;
    descs = NULL;
    descCount = 0;
    emitterCount = 0;
}

// The compiler's local destructor of the text parser (func_801357B0), behind its vtable copy.
INCLUDE_ASM("src/seg3/particle_effect_set", func_801357B0);

s32 ParticleEffectSet::getHeapId() {
    return gParticleEffectSetHeapId;
}

s32 ParticleEffectSet::isLoaded() {
    return descs != NULL;
}

u32 ParticleEffectSet::getEmitterCount() {
    return emitterCount;
}

u32 ParticleEffectSet::getEffectCount() {
    return descCount;
}
