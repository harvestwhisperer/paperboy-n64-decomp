#include "common.h"
#include "types/pulsing_object.h"
#include "types/round_clock.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "ultra_gu.h"
#include "src/main/game_context.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/chase_camera.h"
#include "ids/objects.h"

void PulsingObject::reset() {
    ScriptedObject::reset();
    pulse = 2.0f;
}

void PulsingObject::release() {
    ScriptedObject::release();
}

PulsingObject::PulsingObject() {
}

PulsingObject::~PulsingObject() {
}

// Draws with the render device's alpha override set from the pulse.
s32 PulsingObject::render() {
    if (desc->kind == OBJKIND_SKY) {
        return 0;
    }
    GameContext* game = gGameContextPtr;
    game->app->renderDevice->setAlphaOverride((pulse - 1.0f) * 200.0f, 1);
    s32 drawn = GameObject::render();
    game->app->renderDevice->clearAlphaOverride();
    return drawn;
}

static inline s32 descKind(GameObject* o) {
    return o->getDesc()->kind;
}

static inline ChaseCamera* chaseCamera() {
    return gChaseCamera;
}

static inline Vec3f* chasePos() {
    return &chaseCamera()->pos;
}

static inline void Entity_setScale(GolModelEntity* e, f32 scale) {
    e->halfExtent = -1.0f;
    e->scale = scale;
}

static inline u32 RoundClock_getTime() {
    return gRoundClock->clock;
}

static inline void vec3_copy(Vec3f* dst, Vec3f* src) {
    *dst = *src;
}

static inline TrackObj* trackObj(WorldObject* o) {
    return o->obj;
}

static inline GolModelEntity* modelEntity(WorldObject* o) {
    return trackObj(o)->entity;
}

// Pulses the model's scale with the frame count; with a description of kind 9, stays just
// above gChaseCamera instead.
void PulsingObject::advance(s32 steps) {
    if (descKind(this) == 9) {
        Vec3f pos;
        vec3_copy(&pos, chasePos());
        pos.z += 1.0f;
        moveTo(&pos, 1);
        return;
    }
    GolModelEntity* entity = modelEntity(getWorldObject());
    pulse = RoundClock_getTime() * 0.003f;
    f32 scale = __cosf(pulse) * __cosf(pulse * 3.0f) * 0.5f + 1.5f;
    pulse = scale;
    Entity_setScale(entity, scale);
    ScriptedObject::advance(steps);
}
