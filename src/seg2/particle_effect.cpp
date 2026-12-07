#include "common.h"
#include "types/particle_system.h"
#include "types/particle_effect.h"
#include "types/game_object.h"
#include "types/particle_effect_record.h"
#include "types/effect_resources.h"
#include "types/gol_texture_set.h"
#include "types/unk_800CAA20.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/effect_resources.h"
#include "src/seg2/particle_system.h"

static inline void addOffset(Vec3f* v, EffectRecordVec3* o) {
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

#ifdef NON_MATCHING
// differs: the two vector addresses of the offset add swap v0/v1
s32 ParticleEffect::update(s32 dt) {
    if (next != NULL) {
        next->update(dt);
    }
    if (unk1C != 0) {
        Unk_800CAA20* handle = (Unk_800CAA20*)obj;
        if (handle != NULL) {
            if (enabled != 0) {
                u32 period = ((ParticleEffectRecord*)record)->unk40;
                if (period != 0) {
                    for (elapsed += dt; period < elapsed; elapsed -= period) {
                        emit(0, NULL, -1);
                    }
                } else {
                    elapsed = 0;
                }
            }
            ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->update(dt);
            if (unk60 != 0) {
                Vec3f pos;
                owner->getPosition(&pos);
                addOffset(&pos, &offset);
                ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->steerTowards(dt, unk64, unk68, &pos);
            }
        } else {
            takeResource(gEffectResources->lists[2].claimAny(this));
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/particle_effect", update__14ParticleEffectl);
#endif

INCLUDE_ASM("src/seg2/particle_effect", emitText__14ParticleEffectPCcl);

INCLUDE_ASM("src/seg2/particle_effect", emit__14ParticleEffectlP5Vec3fl);

void ParticleEffect::releaseResource() {
    Effect::releaseResource();
}

#ifdef NON_MATCHING
// differs: the arguments are loaded in another order, leaving the jal delay slot empty in the ROM
void ParticleEffect::takeResource(Unk_800CAA20* handle) {
    GolTextureSet* textures;

    Effect::takeResource(handle);
    textures = (GolTextureSet*)record->unkC;
    ((ParticleSystem*)handle->unk3C)->setShapeAndMaterial((GolMaterial*)textures->getTexture(0), unk20, unk28, unk24, unk2C, unk30, (Vec3f*)&unk38);
}
#else
INCLUDE_ASM("src/seg2/particle_effect", takeResource__14ParticleEffectP12Unk_800CAA20);
#endif

void ParticleEffect::deactivate() {
    Effect::deactivate();
}

void ParticleEffect::activate() {
    Effect::activate();
}

s32 ParticleEffect::draw() {
    Effect::draw();
    if (unk1C != 0 && obj != 0) {
        ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->draw((GolRenderDevice*)gGameContextPtr->unk48->unk78);
    }
    return 0;
}

void ParticleEffect::release() {
    Effect::release();
}

void ParticleEffect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    ParticleEffectRecord* rec = (ParticleEffectRecord*)record;

    unk20 = rec->unk28;
    unk24 = rec->unk2C;
    unk28 = rec->unk30;
    unk2C = rec->unk34;
    unk30 = rec->unk38;
    unk34 = rec->unk3C;
    unk38 = rec->unk48;
    unk60 = rec->unk80;
    unk64 = rec->unk84;
    unk68 = rec->unk88;
    offset = rec->unk74;
    Effect::setup(type, owner, record);
}

INCLUDE_RODATA("src/seg2/particle_effect", _vt.14ParticleEffect);


ParticleEffect::~ParticleEffect() {
}


ParticleEffect::ParticleEffect() {
    elapsed = 0;
    enabled = 0;
}

void ParticleEffect::disable() {
    enabled = 0;
}

void ParticleEffect::enable() {
    enabled = 1;
}

f32 ParticleEffect::getHeight() {
    return unk28;
}

f32 ParticleEffect::getWidth() {
    return unk20;
}

void ParticleEffect::setHeight(f32 v) {
    unk28 = v;
}

void ParticleEffect::setWidth(f32 v) {
    unk20 = v;
}
