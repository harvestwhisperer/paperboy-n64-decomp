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
#include "types/chase_camera.h"
#include "types/text_renderer.h"
#include "src/main/name_utils.h"
#include "src/main/math.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/text_renderer.h"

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

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_addTo(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

// Writes `str` in particles, one per character, centred on the owner and running along the
// camera's right-hand side (`arg` is the object to emit from; NULL: the owner).
#ifdef NON_MATCHING
void ParticleEffect::emitText(const char* str, s32 arg) {  // differs: the character is sign-extended for getAdvance (the ROM passes the byte as loaded) and the loop test is laid out differently
    ChaseCamera* cam = gChaseCamera;
    Vec3f fwd;
    Vec3f up;
    Vec3f side;
    Vec3f pos;
    Vec3f step;
    f32 half;
    f32 width;

    if (cam == NULL) {
        return;
    }
    half = (s32)(strlen(str) >> 1);
    width = unk20;
    cam->getOrientation(&fwd, &up);
    vec3_cross(&side, &fwd, &up);
    vec3_normalize(&side, &side);
    vec3_scaleTo(&step, &side, width * half);
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    vec3_addTo(&pos, &step);
    while (*str != '\0') {
        u8 ch = *str;

        emit(arg, &pos, ch);
        gTextRenderer->scale = 1.0f;
        vec3_scaleTo(&step, &side, gTextRenderer->getAdvance(ch) * -width);
        str++;
        vec3_addTo(&pos, &step);
    }
}
#else
INCLUDE_ASM("src/seg2/particle_effect", emitText__14ParticleEffectPCcl);
#endif

// -256..255 from the shared random table (name_utils).
static inline s32 randomSpread() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return (gRandTable[gRandIndex] & 0x1FF) - 0x100;
}

// Emits the record's count of particles from `arg` (an object; NULL: the owner): at its
// position plus the record's offset (in its frame) and `pos` if given, moving with the record's
// velocity (in its frame) spread at random. A character other than -1 sets the particle's
// material to the text renderer's glyph; a space emits nothing.
#ifdef NON_MATCHING
void ParticleEffect::emit(s32 arg, Vec3f* pos, s32 ch) {  // differs: the count test (compared with -1 after the decrement) and the glyph's character sign-extended
    GameObject* src = (GameObject*)arg;
    ParticleEffectRecord* rec;
    s32 n;

    if (src == NULL) {
        src = owner;
    }
    rec = (ParticleEffectRecord*)record;
    n = rec->unk44;
    if (unk1C == 0 || obj == NULL) {
        return;
    }
    while (n-- != 0) {
        EffectRecordVec3 off;
        Vec3f at;
        Vec3f fwd;
        Vec3f up;
        Vec3f side;
        Vec3f v;
        Vec3f vel;
        Vec3f tmp;
        Particle* p;

        src->getOrientation(&fwd, &up);
        vec3_cross(&side, &fwd, &up);
        *(EffectRecordVec3*)&v = rec->unk54;
        v.x += randomSpread() * rec->unk60.x;
        v.y += randomSpread() * rec->unk60.y;
        v.z += randomSpread() * rec->unk60.z;
        vel.z = 0.0f;
        vel.y = 0.0f;
        vel.x = 0.0f;
        vec3_scaleTo(&tmp, &fwd, v.x);
        vec3_addTo(&vel, &tmp);
        vec3_scaleTo(&tmp, &side, v.y);
        vec3_addTo(&vel, &tmp);
        vec3_scaleTo(&tmp, &up, v.z);
        vec3_addTo(&vel, &tmp);
        src->getPosition(&at);
        off = rec->unk74;
        vec3_scaleTo(&tmp, &fwd, off.x);
        vec3_addTo(&at, &tmp);
        vec3_scaleTo(&tmp, &side, off.y);
        vec3_addTo(&at, &tmp);
        vec3_scaleTo(&tmp, &up, off.z);
        vec3_addTo(&at, &tmp);
        if (pos != NULL) {
            vec3_addTo(&at, pos);
        }
        ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->width = unk20 * 32.0f;
        ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->height = unk28 * 32.0f;
        if (ch != ' ') {
            p = ((ParticleSystem*)((Unk_800CAA20*)obj)->unk3C)->spawn(&at, &vel, 1000);
            if (ch != -1) {
                // the glyph image's first material
                p->unk3C = **(GolMaterial***)((u8*)gTextRenderer->getGlyphImage(ch) + 8);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/particle_effect", emit__14ParticleEffectlP5Vec3fl);
#endif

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
