#include "common.h"
#include "types/palette_cycle_effect.h"
#include "types/game_object.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/n64_material_set.h"
#include "types/palette_cycle_record.h"
#include "types/gol_texture_set.h"
#include "types/gol_surface.h"

// Moves palette entries first+1..last down one place and the first to the end.
void PaletteCycleEffect::cycle() {
    ColorRGBA colors[256];
    ColorRGBA tmp;
    GolPaletteBase* palette;
    u32 i;

    if (unk1C == 0 || enabled == 0 || surface == NULL) {
        return;
    }
    palette = surface->getPalette();
    if (palette == NULL) {
        return;
    }
    palette->getEntries((u8*)colors, 0, last + 1);
    tmp = colors[first];
    for (i = first; i < (u32)last; i++) {
        colors[i] = colors[i + 1];
    }
    colors[last] = tmp;
    palette->setEntries(colors, 0, last + 1);
}

void PaletteCycleEffect::releaseResource() {
    Effect::releaseResource();
}

void PaletteCycleEffect::takeResource(Unk_800CAA20* handle) {
    Effect::takeResource(handle);
}

void PaletteCycleEffect::deactivate() {
    Effect::deactivate();
}

void PaletteCycleEffect::activate() {
    Effect::activate();
}

s32 PaletteCycleEffect::draw() {
    Effect::draw();
    return 0;
}

s32 PaletteCycleEffect::update(s32 dt) {
    if (next != NULL) {
        next->update(dt);
    }
    if (unk1C != 0 && enabled != 0) {
        if (period != 0) {
            for (elapsed += dt; period < elapsed; elapsed -= period) {
                cycle();
            }
        } else {
            elapsed = 0;
        }
    }
    return 0;
}

void PaletteCycleEffect::release() {
    Effect::release();
}

void PaletteCycleEffect::setup(s32 type, GameObject* owner, EffectRecord* record) {
    PaletteCycleRecord* rec = (PaletteCycleRecord*)record;
    GolMaterial* mat;

    first = rec->unk20;
    texture = rec->unk2C;
    last = rec->unk24;
    rate = rec->unk28;
    period = 1000 / rate;
    Effect::setup(type, owner, record);
    mat = owner->obj->obj->materials->getMaterial(texture);
    if (mat != NULL) {
        surface = mat->texture;
    } else {
        surface = NULL;
    }
}

INCLUDE_RODATA("src/seg2/palette_cycle_effect", _vt.18PaletteCycleEffect);


PaletteCycleEffect::~PaletteCycleEffect() {
}


PaletteCycleEffect::PaletteCycleEffect() {
    elapsed = 0;
    enabled = 1;
}

void PaletteCycleEffect::disable() {
    enabled = 0;
}

void PaletteCycleEffect::enable() {
    enabled = 1;
}
