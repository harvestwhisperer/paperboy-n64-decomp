#include "common.h"
#include "types/trail_effect.h"
#include "types/unk_800CAA20.h"
#include "types/effect_resources.h"
#include "src/main/name_utils.h"
#include "src/seg2/trail.h"
#include "src/seg2/effect_resources.h"
#include "src/seg2/trail_effect.h"
#include "types/app.h"
#include "types/game.h"
#include "types/game_object.h"
#include "types/scripted_object.h"
#include "types/track_obj.h"
#include "types/n64_material_set.h"
#include "types/trail_effect_record.h"
#include "src/main/math.h"
#include "src/main/game_context.h"
#include "ultra_gu.h"

// The three colours takeResource hands to setColors.
static const ColorRGBA sTrailColor0 = { 0xFF, 0xFF, 0x80, 0xFF };
static const ColorRGBA sTrailColor1 = { 0xFF, 0xFF, 0xFF, 0xFF };
static const ColorRGBA sTrailColor2 = { 0x7D, 0x7D, 0x19, 0xFF };

static inline EffectRecord* recordOf(Effect* e) {
    return e->record;
}

static inline N64App* app() {
    return gGameContextPtr->unk48;
}

static inline N64MaterialSet* materialsOf(EffectRecord* rec) {
    return (N64MaterialSet*)rec->unkC;
}

static inline void vec3_add(Vec3f* v, Vec3f* d) {
    v->x = d->x + v->x;
    v->y = d->y + v->y;
    v->z = d->z + v->z;
}

// out = to - from; returns its length.
static inline f32 vec3_diff(Vec3f* out, Vec3f* to, Vec3f* from) {
    f32 dx = to->x - from->x;
    f32 dy;
    f32 dz;
    f32 xx = dx * dx;

    out->x = dx;
    dy = to->y - from->y;
    out->y = dy;
    dz = to->z - from->z;
    out->z = dz;
    return sqrtf(xx + dy * dy + dz * dz);
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// A random byte of the shared table (name_utils) as -127..128, times 1/64.
static inline f32 randomByte() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return ((u8)gRandTable[gRandIndex] - 0x7F) * 0.015625f;
}

// The next entry of the shared random table (name_utils), as -0.5..0.5.
static inline f32 randomSigned() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return gRandTable[gRandIndex] / 1023.0f - 0.5f;
}

void TrailEffect::enable() {
}

void TrailEffect::disable() {
}

TrailEffect::TrailEffect() {
}

TrailEffect::~TrailEffect() {
}

void TrailEffect::release() {
    if (unk84 != NULL) {
        delete[] (u8*)unk84;
    }
    unk84 = NULL;
    Effect::release();
}

s32 TrailEffect::update(s32 dt) {
    if (next != NULL) {
        next->update(dt);
    }
    if (unk1C != 0 && obj == 0) {
        takeResource(gEffectResources->lists[5].claimAny(this));
    }
    return 0;
}

void TrailEffect::func_8011D410() {
}

void TrailEffect::activate() {
    Effect::activate();
}

void TrailEffect::deactivate() {
    Effect::deactivate();
}

void TrailEffect::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
    ((Trail*)handle->unk3C)->build(&params);
    ((Trail*)handle->unk3C)->setColors(&sTrailColor0, &sTrailColor1, &sTrailColor2);
}

void TrailEffect::releaseResource() {
    Effect::releaseResource();
}

void TrailEffect::nextJitter() {
    jitter[jitterIndex++] = randomSigned() * jitterScale;
    if (jitterIndex >= jitterCount) {
        jitterIndex = 0;
    }
}

void TrailEffect::refillJitter() {
    u32 i;

    for (i = 0; i < jitterCount; i++) {
        nextJitter();
    }
}

// Sets the trail up from the record: material 0 of its material set, the section count,
// width, steps and scale, the offsets across; one jitter entry per point along.
// Sets the trail up from the record: material 0 of its material set, the section count,
// width, steps and scale, the offsets across; one jitter entry per point along.
void TrailEffect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    TrailEffectRecord* rec = (TrailEffectRecord*)record;
    u32 i;

    this->record = record;
    unk20 = 50;
    unk24 = 0;
    params.platform = app()->unk6C;
    params.device = (GolRenderDevice*)app()->unk78;
    params.material = materialsOf(recordOf(this))->getMaterial(0);
    params.sections = rec->unk28;
    params.width = rec->unk2C;
    params.scale = rec->unk34;
    params.steps = rec->unk30;
    *(TrailEffectRecord_Item*)&params.unk4C = *(TrailEffectRecord_Item*)&rec->unk68;
    step = 1.0f / rec->unk28;
    jitterCount = rec->unk28 * rec->unk30;
    jitterScale = 5.0f;
    unk84 = new u8[rec->unk28 * 12];
    for (i = 0; i < 6; i++) {
        *(TrailEffectRecord_Item*)params.offsets[i] = rec->unk38[i];
    }
    Effect::setup(type, owner, record);
}

// A lightning-like arc from the owner (plus the record's offset) to its target: the trail runs
// in `sections` steps, each point pushed off the line at random, the most at the middle.
s32 TrailEffect::draw() {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f target;
    Vec3f delta;
    Vec3f r;
    Vec3f perp;
    Vec3f n;
    Vec3f proj;
    TrailEffectRecord* rec;
    ScriptedObject* tgt;
    f32 dist;
    f32 phaseStep;
    f32 phase;
    u32 i;

    Effect::draw();
    if (unk1C == 0 || obj == NULL) {
        return 0;
    }
    rec = (TrailEffectRecord*)record;
    if (!owner->isInstanced()) {
        return 0;
    }
    tgt = ((ScriptedObject*)owner)->getTargetObject();
    if (tgt == NULL) {
        return 0;
    }
    pos = owner->pos;
    vec3_add(&pos, (Vec3f*)&rec->unk70);
    owner->getOrientation(&dir, &up);
    tgt->getPosition(&target);
    dist = vec3_diff(&delta, &target, &pos);
    vec3_normalize(&delta, &dir);
    vec3_scale(&delta, step);
    phaseStep = step * 3.1415927f;
    ((Trail*)obj->unk3C)->start(&pos, &dir);
    phase = phaseStep;
    for (i = 0; i < (u32)rec->unk28; i++) {
        f32 s;
        f32 d;

        vec3_add(&pos, &delta);
        s = __sinf(phase);
        r.x = randomByte() * s;
        r.y = randomByte() * s;
        r.z = randomByte() * s + s * dist * 0.25f;
        vec3_normalize(&dir, &n);
        d = r.x * n.x + r.y * n.y + r.z * n.z;
        proj.x = n.x * d;
        proj.y = n.y * d;
        proj.z = n.z * d;
        perp.x = r.x - proj.x;
        perp.y = r.y - proj.y;
        perp.z = r.z - proj.z;
        vec3_sum(&r, &pos, &perp);
        phase += phaseStep;
        ((Trail*)obj->unk3C)->addLine(&r);
    }
    ((Trail*)obj->unk3C)->end();
    ((Trail*)obj->unk3C)->draw((GolRenderDevice*)app()->unk78);
    return 0;
}
