#include "common.h"
#include "types/unk_800B7DD8.h"
#include "types/unk_800BC580.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_B1CC0", D_800B7DC0);

#ifdef NON_MATCHING
// differs: the ROM reads style->scale twice, through two copies of the pointer
// Draws the caption: blinking, scrolling, or still.
s32 Unk_800B7DD8::vfunc27() {
    Unk_801158A8* text = D_80129060;
    text->scale = 1.0f;
    Unk_800B7DD8_Desc* desc = (Unk_800B7DD8_Desc*)props;
    if (desc != NULL) {
        Unk_800B7DD8_Style* style = &desc->style;
        u8 colour = style->colour;
        if (colour >= 7) {
            colour = 0;
        }
        text->scale = style->scale == 0xFF ? 1.0f : style->scale / 100.0f;
        if (shown && desc->blinks && delay <= 0.0f) {
            text->unk14 = colour;
            text->unkC = 1;
            text->func_80114BB0(desc->text, this, pos, 0.0f, 1.0f, 1);
        } else if (shown && desc->scrolls) {
            text->unk14 = colour;
            text->unkC = 0;
            text->func_8011549C(desc->text, this, pos, 0.0f, desc->bottom, desc->top);
        } else {
            s32 still = FALSE;
            if (!desc->scrolls) {
                still = !desc->blinks;
            }
            if (still) {
                text->unk14 = colour;
                text->unkC = 1;
                text->func_80114BB0(desc->text, this, 0.0f, 0.0f, 1.2f, 1);
            }
        }
        text->unkC = 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B1CC0", func_800E98E0);
#endif

// Blinks the caption: shown for onTime, hidden for offTime, until duration is up.
void Unk_800B7DD8::func_800E9A60(s32 dt, Unk_800B7DD8_Desc* desc) {
    if (delay <= 0.0f) {
        s32 running = FALSE;
        if (desc->duration == 0 || elapsed < desc->duration) {
            running = TRUE;
        }
        if (running) {
            if (shown) {
                if (desc->onTime < timer) {
                    shown = !shown;
                    timer = 0;
                } else {
                    timer += dt;
                }
            } else if (desc->offTime < timer) {
                shown = TRUE;
                timer = 0;
            } else {
                timer += dt;
            }
        }
    }
    if (delay > 0.0f) {
        delay -= dt;
    }
    if (desc->duration != 0) {
        elapsed += dt;
        if (elapsed >= desc->duration) {
            elapsed = 0;
            shown = FALSE;
            ((Unk_800B7570*)desc)->func_800E7990(1);
            func_800FA530();
        }
    }
}

void Unk_800B7DD8::vfunc60() {
    delay = ((Unk_800B7DD8_Desc*)props)->delay;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x7A, 0);
}

INCLUDE_RODATA("src/seg2/tu_B1CC0", D_800B7DD8);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800B7DD8)
Unk_800B7DD8::~Unk_800B7DD8() {
}
#else
INCLUDE_ASM("src/seg2/tu_B1CC0", func_800E9BBC);
#endif

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__12Unk_800B7DD8, _vt.12Unk_800B7DD8)
Unk_800B7DD8::Unk_800B7DD8() {
}
#else
INCLUDE_ASM("src/seg2/tu_B1CC0", func_800E9BE0);
#endif

void Unk_800B7DD8::vfunc24() {
    Unk_800B7570::vfunc24();
}

// Scrolls the caption up or down by scrollStep, wrapping back to its start.
void Unk_800B7DD8::func_800E9C30(s32 dt, Unk_800B7DD8_Desc* desc) {
    Unk_801158A8* text = D_80129060;
    if (desc->direction == 0) {
        f32 limit = desc->top;
        if (pos < limit + text->func_801152C4(desc->text)) {
            pos = pos + desc->scrollStep;
        } else {
            pos = desc->start;
        }
    }
    if (desc->direction == 1) {
        f32 limit = desc->bottom;
        if (limit - text->func_801152C4(desc->text) < pos) {
            pos = pos - desc->scrollStep;
        } else {
            pos = desc->start;
        }
    }
}

void Unk_800B7DD8::vfunc26(s32 dt) {
    obj->vfunc3(dt);
    Unk_800B7DD8_Desc* desc = (Unk_800B7DD8_Desc*)props;
    if (desc->blinks) {
        func_800E9A60(dt, desc);
    }
    if (desc->scrolls) {
        func_800E9C30(dt, desc);
    }
}

void Unk_800B7DD8::vfunc57() {
    Unk_800B7570::vfunc57();
    shown = TRUE;
    timer = 0;
    pos = 0;
    delay = 0;
    elapsed = 0;
}

void Unk_800B7DD8::func_800E9DBC(s32 elapsed) {
    this->elapsed = elapsed;
}

void Unk_800B7DD8::vfunc74() {
}

void Unk_800B7DD8::vfunc73() {
}

void Unk_800B7DD8::vfunc72() {
}

void Unk_800B7DD8::vfunc71() {
}

void Unk_800B7DD8::vfunc68() {
}

s32 Unk_800B7DD8::vfunc67() {
    return 1;
}

void Unk_800B7DD8::vfunc70() {
}

s32 Unk_800B7DD8::vfunc69() {
    return 1;
}

void Unk_800B7DD8::vfunc66() {
}

void Unk_800B7DD8::vfunc64() {
}

s32 Unk_800B7DD8::vfunc65() {
    return 1;
}

s32 Unk_800B7DD8::vfunc63() {
    return 1;
}

void Unk_800B7DD8::vfunc62() {
}

void Unk_800B7DD8::vfunc61() {
}
