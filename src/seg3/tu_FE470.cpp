#include "common.h"
#include "types/unk_8012A208.h"
#include "types/unk_800B6950.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "types/game.h"
#include "types/app.h"
#include "types/unk_800BC580.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg3/tu_FE470", D_8012A1E0);

// Draws the lines inside the window (heights -8..12), fading those near its edges.
s32 Unk_8012A208::vfunc27() {
    Unk_800F1B78_Props6* p = (Unk_800F1B78_Props6*)props;
    Unk_801158A8* text = D_80129060;
    text->scale = 0.8f;
    text->unkC = 1;
    text->unk14 = 1;
    u32 i = first;
    f32 y = pos;
    for (; i < count; i++) {
        if (y >= -8.0f && y <= 12.0f) {
            s32 alpha = 255;
            if (y < -7.0f) {
                alpha = 255 - (s32)((-7.0f - y) * 255.0f);
            }
            if (y > 11.0f) {
                alpha = 255 - (s32)((y - 11.0f) * 255.0f);
            }
            if (alpha < 0) {
                alpha = 0;
            } else if (alpha > 255) {
                alpha = 255;
            }
            ((GolRenderDevice*)D_8006AB04->unk48->unk78)->vfunc46(alpha, 1);
            text->func_80114BB0((char*)&p->entries[i], this, 0.0f, y, 1.0f, 0);
            ((GolRenderDevice*)D_8006AB04->unk48->unk78)->vfunc47();
        }
        y -= lineHeight;
    }
    return 0;
}

s32 Unk_8012A208::vfunc65() {
    return 1;
}

s32 Unk_8012A208::vfunc63() {
    return 1;
}

void Unk_8012A208::vfunc62() {
}

void Unk_8012A208::vfunc61() {
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/tu_FE470", D_8012A208);

// Starts the lines below the window.
void Unk_8012A208::vfunc60() {
    Unk_800F1B78_Props6* p = (Unk_800F1B78_Props6*)props;
    first = 0;
    lineHeight = 1.2f;
    count = p->unk54;
    pos = -10.0f;
    end = (u32)p->unk54 * lineHeight + 12.0f;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012A208)
Unk_8012A208::~Unk_8012A208() {
}
#else
INCLUDE_ASM("src/seg3/tu_FE470", func_801363D8);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_8012A208)
Unk_8012A208::Unk_8012A208() {
}
#else
INCLUDE_ASM("src/seg3/tu_FE470", func_801363FC);
#endif

void Unk_8012A208::vfunc24() {
    Unk_800B7570::vfunc24();
}

// Scrolls; once the last line has left, starts again below and tells the hub.
void Unk_8012A208::vfunc26(s32 dt) {
    obj->vfunc3(dt);
    pos += dt * 0.001f;
    if (pos >= end) {
        pos = -12.0f;
        D_80128010->func_800DD8D8(0);
    }
}

void Unk_8012A208::vfunc57() {
    Unk_800B7570::vfunc57();
}

void Unk_8012A208::vfunc74() {
}

void Unk_8012A208::vfunc73() {
}

void Unk_8012A208::vfunc72() {
}

void Unk_8012A208::vfunc71() {
}

void Unk_8012A208::vfunc68() {
}

s32 Unk_8012A208::vfunc67() {
    return 1;
}

void Unk_8012A208::vfunc70() {
}

s32 Unk_8012A208::vfunc69() {
    return 1;
}

void Unk_8012A208::vfunc66() {
}

void Unk_8012A208::vfunc64() {
}
