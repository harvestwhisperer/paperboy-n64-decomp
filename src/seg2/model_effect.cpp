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

INCLUDE_RODATA("src/seg2/model_effect", sModelEffectUp);

INCLUDE_ASM("src/seg2/model_effect", update__11ModelEffectl);

INCLUDE_RODATA("src/seg2/model_effect", _vt.11ModelEffect);

s32 ModelEffect::draw() {
    Effect::draw();
    if (unk1C != 0 && obj != 0) {
        if (record->unk0 == 0x28) {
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
