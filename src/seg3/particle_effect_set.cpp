#include "common.h"
#include "types/particle_effect_set.h"
#include "src/seg3/particle_effect_set.h"

s32 gParticleEffectSetHeapId = -1;

u32 ParticleEffectSet::getEffectCount() {
    return descCount;
}

u32 ParticleEffectSet::getEmitterCount() {
    return emitterCount;
}

s32 ParticleEffectSet::isLoaded() {
    return descs != NULL;
}

s32 ParticleEffectSet::getHeapId() {
    return gParticleEffectSetHeapId;
}

// Here: the text parser's implicit destructor is emitted just before these accessors.
#include "types/emitter_desc.h"
#include "types/gol_text_parser.h"
#include "types/gol_bin_parser.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"

ParticleEffectSet::ParticleEffectSet() {
    emitters = NULL;
    descs = NULL;
    descCount = 0;
    emitterCount = 0;
}

ParticleEffectSet::~ParticleEffectSet() {
    ParticleEffectSet::clear();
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

ParticleEmitter* ParticleEffectSet::getEmitter(u32 index) {
    return &emitters[index];
}

s32 ParticleEffectSet::hasEffect(const char* name) {
    return findByName(name) != NULL;
}

// Stops the effect a slot holds and frees the slot.
void ParticleEffectSet::stopEffect(EmitterSlot* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->kill();
    }
    slot->emitter = NULL;
    slot->flags &= ~EMITTER_SLOT_IN_USE;
}

// Ends the effect a slot holds (its particles finish) and frees the slot.
void ParticleEffectSet::endEffect(EmitterSlot* slot) {
    if (slot->emitter != NULL) {
        slot->emitter->finish();
    }
    slot->emitter = NULL;
    slot->flags &= ~EMITTER_SLOT_IN_USE;
}

// Stops every running emitter.
void ParticleEffectSet::stopAll() {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & PARTICLES_RUNNING) {
            e->kill();
        }
    }
}

// Advances the running emitters by `dt` ms.
void ParticleEffectSet::update(s32 dt) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & PARTICLES_RUNNING) {
            e->update(dt);
        }
    }
}

void ParticleEffectSet::drawLate(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & PARTICLES_RUNNING) {
            e->drawLate(dev);
        }
    }
}

// Draws the running emitters.
void ParticleEffectSet::draw(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (e->particles.flags & PARTICLES_RUNNING) {
            e->draw(dev);
        }
    }
}

void ParticleEffectSet_SetHeapId(s32 heap) {
    gParticleEffectSetHeapId = heap;
}

// Loads the set: `count` emitters (particle systems from `platform`), and the descriptions of the
// `.emb` file `path` (binary or text).
void ParticleEffectSet::load(u32 count, N64Platform* platform, GolRenderDevice* dev, MaterialAnim* maf,
                                 const char* path, s32 binary) {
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

static inline s32 slotInUse(EmitterSlot* slot) {
    return slot->flags & EMITTER_SLOT_IN_USE;
}

static inline void takeSlot(EmitterSlot* slot) {
    slot->flags |= EMITTER_SLOT_IN_USE;
}

static inline void setEmitter(EmitterSlot* slot, ParticleEmitter* e) {
    slot->emitter = e;
}

static inline void setSlot(ParticleEmitter* e, EmitterSlot* slot) {
    e->slot = slot;
}

// Starts the description `name` on a free emitter, else on the one running the description of
// lowest priority (if lower than this one's), at `pos` and turned to `forward`/`up` when given.
// Returns the slot holding the emitter when the effect runs until stopped, else NULL.
EmitterSlot* ParticleEffectSet::startEffect(const char* name, Vec3f* pos, Vec3f* forward, Vec3f* up) {
  
    // emitter loop (one more saved register)
    ParticleEmitter* victim = NULL;
    u32 minPriority = 0xFF;
    EmitterDesc* desc = (EmitterDesc*)findByName(name);
    u32 s;
    u32 i;

    for (s = 0; s < EMITTER_SLOT_COUNT; s++) {
        if (!slotInUse(&slots[s])) {
            break;
        }
    }
    if (s == EMITTER_SLOT_COUNT) {
        return NULL;
    }
    for (i = 0; i < emitterCount; i++) {
        ParticleEmitter* e = (ParticleEmitter*)(i * sizeof(ParticleEmitter) + (u32)emitters);
        if (!(e->particles.flags & PARTICLES_RUNNING)) {
            e->start(desc);
            if (forward != NULL && up != NULL) {
                emitters[i].orient(forward, up);
            }
            if (pos != NULL) {
                emitters[i].setPosition(pos);
            }
            if (desc->duration == -1) {
                takeSlot(&slots[s]);
                setEmitter(&slots[s], &emitters[i]);
                setSlot(&emitters[i], &slots[s]);
                return &slots[s];
            }
            return NULL;
        }
        if (e->desc != NULL) {
            if (minPriority < e->desc->priority) {
                continue;
            }
            minPriority = e->desc->priority;
            victim = e;
        } else {
            minPriority = 0;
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
    takeSlot(&slots[s]);
    setEmitter(&slots[s], victim);
    setSlot(victim, &slots[s]);
    return &slots[s];
}
