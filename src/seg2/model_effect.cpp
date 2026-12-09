#include "common.h"
#include "types/model_effect.h"
#include "types/unk_800CAA20.h"
#include "types/effect_record.h"
#include "types/game.h"
#include "types/gol_model_entity.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/route_map.h"
#include "src/seg2/player.h"
#include "src/seg2/model_effect.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/effect_resources.h"
#include "src/main/math.h"
#include "src/main/game_context.h"
#include "types/game_object.h"
#include "types/game_settings.h"
#include "types/player.h"
#include "types/track_obj.h"
#include "types/n64_material_set.h"
#include "types/gol_material.h"
#include "types/effect_resources.h"
#include "ids/tokens/edb.h"

INCLUDE_RODATA("src/seg2/model_effect", sModelEffectUp);

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// Keeps the model at the owner. Records 0x28 (a ring) grow by 0.03 a frame and fade with it,
// and disable themselves at 30; the others (the throw arrow) point along the owner's facing,
// flattened, turned by the throw angle (0..100, 50 straight ahead; mirrored for the left arrow)
// and pushed toward the motion, two up-vectors above the owner. Without a model it claims the
// record's model from list 1.
#ifdef NON_MATCHING
s32 ModelEffect::update(s32 dt) {  // differs: frame 8 bytes larger (one more saved float), the arrow branch scheduled differently
    if (unk1C != 0 && enabled != 0) {
        if (obj != NULL) {
            Vec3f fwd;
            Vec3f up;
            Vec3f side;
            Vec3f motion;
            Vec3f pos;
            f32 speed;

            owner->getOrientation(&fwd, &up);
            owner->getMotion(&motion, &speed);
            pos = owner->pos;
            GolModelEntity* model = obj->entity;
            if (record->unk0 == EDB_Grow) {
                GolMaterialSettings settings;
                f32 scale = (u32)(dt * 30) * 0.001f + model->scale;
                GolMaterial* mat = obj->materials->getMaterial(0);

                mat->exportTo(&settings);
                settings.dstBlend = -0x1C - (s32)(scale * 7.0f);
                mat->importFrom((GolRenderDeviceCaps*)gGameContextPtr->unk48->unk78, &settings);
                if (scale >= 30.0f) {
                    disable();
                } else {
                    model->scale = scale;
                    model->halfExtent = -1.0f;
                }
                model->setPosition(&pos);
                model->setOrientation(&fwd, &up);
            } else {
                Vec3f dir;
                Vec3f axis;
                f32 angle;

                vec3_cross(&side, &fwd, &up);
                fwd.z = 0.0f;
                if (fwd.x == 0.0f && fwd.y == 0.0f && fwd.z == 0.0f) {
                    fwd.z = 1.0f;
                }
                side.z = 0.0f;
                vec3_normalize(&side, &side);
                vec3_normalize(&fwd, &fwd);
                axis = sModelEffectUp;
                dir = fwd;
                angle = (((gGameSettings->getThrowAngle() & 0xFF) - 50) * 0.9f) * 0.017453292519943295;
                if (gPlayer->isArrowLeft()) {
                    angle = -angle;
                    dir.x -= side.x;
                    dir.y -= side.y;
                    dir.z -= side.z;
                } else {
                    dir.x += side.x;
                    dir.y += side.y;
                    dir.z += side.z;
                }
                dir.x *= 22.0f;
                dir.y *= 22.0f;
                dir.z *= 22.0f;
                if (angle != 0.0f) {
                    vec3_rotate_axis_angle(&dir, &dir, &axis, angle);
                }
                motion.z = 0.0f;
                dir.x += motion.x;
                dir.y += motion.y;
                dir.z += motion.z;
                if (motion.x == 0.0f && motion.y == 0.0f && motion.z == 0.0f) {
                    motion.x = 1.0f;
                }
                vec3_normalize(&dir, &dir);
                model->setOrientation(&dir, &up);
                pos.x += up.x;
                pos.y += up.y;
                pos.z += up.z;
                pos.x += up.x;
                pos.y += up.y;
                pos.z += up.z;
                model->setPosition(&pos);
            }
        } else {
            takeResource(gEffectResources->lists[1].claimByName((const char*)&record->unk14, this));
        }
    }
    return Effect::update(dt);
}
#else
INCLUDE_ASM("src/seg2/model_effect", update__11ModelEffectl);
#endif

INCLUDE_RODATA("src/seg2/model_effect", _vt.11ModelEffect);

s32 ModelEffect::draw() {
    Effect::draw();
    if (unk1C != 0 && obj != 0) {
        if (record->unk0 == EDB_Grow) {
            if (enabled != 0) {
                ((Unk_800CAA20*)obj)->model->draw((GolRenderDevice*)gGameContextPtr->unk48->unk78);
            }
        } else {
            s32 show = FALSE;
            // Player 0x94, bit 4
            if (gRouteMap->unk60 != 0 && enabled != 0) {
                s32 bit = (*(u32*)((u8*)gPlayer + 0x94) >> 4) & 1;
                show = bit == 0;
            }
            if (show) {
                ((Unk_800CAA20*)obj)->model->draw((GolRenderDevice*)gGameContextPtr->unk48->unk78);
            }
        }
    }
    return 0;
}

void ModelEffect::disable() {
    enabled = 0;
}

void ModelEffect::enable() {
    enabled = 1;
    switch (record->unk0) {
        case 0x27:
            break;
        case 0x28:
            if (unk1C != 0 && obj != 0) {
                GolModelEntity* model = ((Unk_800CAA20*)obj)->model;
                model->halfExtent = -1.0f;
                model->scale = 1.0f;
            }
            break;
    }
}

void ModelEffect::releaseResource() {
    Effect::releaseResource();
}

void ModelEffect::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void ModelEffect::deactivate() {
    Effect::deactivate();
}

void ModelEffect::activate() {
    Effect::activate();
}

void ModelEffect::release() {
    Effect::release();
}

void ModelEffect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    Effect::setup(type, owner, record);
    enabled = 0;
}


ModelEffect::~ModelEffect() {
}


ModelEffect::ModelEffect() {
}
