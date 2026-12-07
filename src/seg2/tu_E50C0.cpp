#include "common.h"
#include "types/trail_effect.h"
#include "types/unk_800CAA20.h"
#include "types/effect_resources.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_E0240.h"
#include "src/seg2/tu_E4DB0.h"
#include "src/seg2/tu_E50C0.h"

INCLUDE_ASM("src/seg2/tu_E50C0", setup__11TrailEffectlP10GameObjectP12EffectRecord);

INCLUDE_ASM("src/seg2/tu_E50C0", draw__11TrailEffect);

INCLUDE_RODATA("src/seg2/tu_E50C0", _vt.11TrailEffect);

// The next entry of the shared random table (tu_DD50), as -0.5..0.5.
static inline f32 randomSigned() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return gRandTable[gRandIndex] / 1023.0f - 0.5f;
}

void TrailEffect::refillJitter() {
    u32 i;

    for (i = 0; i < jitterCount; i++) {
        jitter[jitterIndex++] = randomSigned() * jitterScale;
        if (jitterIndex >= jitterCount) {
            jitterIndex = 0;
        }
    }
}

void TrailEffect::nextJitter() {
    jitter[jitterIndex++] = randomSigned() * jitterScale;
    if (jitterIndex >= jitterCount) {
        jitterIndex = 0;
    }
}

void TrailEffect::releaseResource() {
    Effect::releaseResource();
}

INCLUDE_RODATA("src/seg2/tu_E50C0", gTrailColor0);

INCLUDE_RODATA("src/seg2/tu_E50C0", gTrailColor1);

INCLUDE_RODATA("src/seg2/tu_E50C0", gTrailColor2);

void TrailEffect::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
    ((Trail*)handle->unk3C)->build(&params);
    ((Trail*)handle->unk3C)->setColors(&gTrailColor0, &gTrailColor1, &gTrailColor2);
}

void TrailEffect::deactivate() {
    Effect::deactivate();
}

void TrailEffect::activate() {
    Effect::activate();
}

void TrailEffect::func_8011D410() {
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

void TrailEffect::release() {
    if (unk84 != NULL) {
        delete[] (u8*)unk84;
    }
    unk84 = NULL;
    Effect::release();
}


TrailEffect::~TrailEffect() {
}


TrailEffect::TrailEffect() {
}

void TrailEffect::disable() {
}

void TrailEffect::enable() {
}
