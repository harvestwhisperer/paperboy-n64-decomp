#include "common.h"
#include "types/render/unk_80003560.h"
#include "types/render/draw_state.h"

void Unk_800BD560::vfunc23(s32 flags) {
}

GolSurface* Unk_800BD560::vfunc6() {
    return surface;
}

void Unk_800BD560::vfunc7() {
    if (drawState != NULL) {
        drawState->func_80010A10(this);
        drawState = NULL;
    }
}

void Unk_800BD560::vfunc69(GolCommonDrawState* ds, GolSurface* surf) {
    if (flags & 1) {
        vfunc7();
    }
    this->surface = surf;
    ds->func_80010A6C(this);
    this->drawState = ds;
    flags = 1;
}

Unk_800BD560::Unk_800BD560() {
    drawState = NULL;
    surface = NULL;
}

void Unk_800BD560::func_8012582C(GolSurface* surf) {
    surface = surf;
}
