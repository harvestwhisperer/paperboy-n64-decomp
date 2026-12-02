#include "common.h"
#include "types/unk_800BC880.h"
#include "types/unk_800BC6D0_owner.h"
#include "types/unk_8011C13C.h"
#include "types/unk_800023D0.h"
#include "types/gol_surface.h"

// Moves palette entries first+1..last down one place and the first to the end.
void Unk_800BC880::func_8011A050() {
    ColorRGBA colors[256];
    ColorRGBA tmp;
    GolPaletteBase* palette;
    u32 i;

    if (unk1C == 0 || enabled == 0 || surface == NULL) {
        return;
    }
    palette = surface->vfunc8();
    if (palette == NULL) {
        return;
    }
    palette->vfunc1((u8*)colors, 0, last + 1);
    tmp = colors[first];
    for (i = first; i < (u32)last; i++) {
        colors[i] = colors[i + 1];
    }
    colors[last] = tmp;
    palette->vfunc2(colors, 0, last + 1);
}

void Unk_800BC880::vfunc12() {
    Unk_800BC6D0::vfunc12();
}

void Unk_800BC880::vfunc11(Unk_800CAA20* handle) {
    Unk_800BC6D0::vfunc11(handle);
}

void Unk_800BC880::vfunc10() {
    Unk_800BC6D0::vfunc10();
}

void Unk_800BC880::vfunc9() {
    Unk_800BC6D0::vfunc9();
}

s32 Unk_800BC880::vfunc4() {
    Unk_800BC6D0::vfunc4();
    return 0;
}

s32 Unk_800BC880::vfunc3(s32 dt) {
    if (next != NULL) {
        next->vfunc3(dt);
    }
    if (unk1C != 0 && enabled != 0) {
        if (period != 0) {
            for (elapsed += dt; period < elapsed; elapsed -= period) {
                func_8011A050();
            }
        } else {
            elapsed = 0;
        }
    }
    return 0;
}

void Unk_800BC880::vfunc2() {
    Unk_800BC6D0::vfunc2();
}

void Unk_800BC880::vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) {
    Unk_8011C13C* rec = (Unk_8011C13C*)record;
    GolTexture* tex;

    first = rec->unk20;
    texture = rec->unk2C;
    last = rec->unk24;
    rate = rec->unk28;
    period = 1000 / rate;
    Unk_800BC6D0::vfunc6(type, owner, record);
    tex = (*owner->unk5C)->textures->vfunc11(texture);
    if (tex != NULL) {
        surface = *(GolSurface**)tex;
    } else {
        surface = NULL;
    }
}

INCLUDE_RODATA("src/seg2/tu_E2430", D_800BC880);

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BC880, _vt.12Unk_800BC880)
Unk_800BC880::~Unk_800BC880() {
}
#else
INCLUDE_ASM("src/seg2/tu_E2430", func_8011A380);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BC880)
Unk_800BC880::Unk_800BC880() {
    elapsed = 0;
    enabled = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_E2430", func_8011A3A4);
#endif

void Unk_800BC880::vfunc8() {
    enabled = 0;
}

void Unk_800BC880::vfunc7() {
    enabled = 1;
}
