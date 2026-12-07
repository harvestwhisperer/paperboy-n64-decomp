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

// Pulses the model's scale with the frame count; with a description of kind 9, stays just
// above gChaseCamera instead.
void PulsingObject::advance(s32 steps) {
    if (desc->kind == 9) {
        Vec3f pos = gChaseCamera->pos;
        pos.z += 1.0f;
        moveTo(&pos, 1);
        return;
    }
    GolModelEntity* entity = obj->obj->entity;
    pulse = gRoundClock->clock * 0.003f;
    f32 scale = __cosf(pulse) * __cosf(pulse * 3.0f) * 0.5f + 1.5f;
    pulse = scale;
    entity->halfExtent = -1.0f;
    entity->scale = scale;
    ScriptedObject::advance(steps);
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/pulsing_object", _vt.13PulsingObject);

// Draws with the render device's vfunc46 set from the pulse.
s32 PulsingObject::render() {
    if (desc->kind == 9) {
        return 0;
    }
    GameContext* game = gGameContextPtr;
    ((GolRenderDevice*)game->unk48->unk78)->setAlphaOverride((pulse - 1.0f) * 200.0f, 1);
    s32 drawn = GameObject::render();
    ((GolRenderDevice*)game->unk48->unk78)->clearAlphaOverride();
    return drawn;
}

PulsingObject::~PulsingObject() {
}

PulsingObject::PulsingObject() {
}

void PulsingObject::release() {
    ScriptedObject::release();
}

void PulsingObject::reset() {
    ScriptedObject::reset();
    pulse = 2.0f;
}
