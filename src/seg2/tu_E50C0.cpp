#include "common.h"
#include "types/unk_800BCA78.h"
#include "types/unk_800CAA20.h"
#include "types/unk_8011CB30.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_E0240.h"
#include "src/seg2/tu_E4DB0.h"
#include "src/seg2/tu_E50C0.h"

INCLUDE_ASM("src/seg2/tu_E50C0", func_8011CCE0);

INCLUDE_ASM("src/seg2/tu_E50C0", func_8011CE3C);

INCLUDE_RODATA("src/seg2/tu_E50C0", D_800BCA78);

// The next entry of the shared random table (tu_DD50), as -0.5..0.5.
static inline f32 randomSigned() {
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    return D_8006ADE0[D_8006B5E0] / 1023.0f - 0.5f;
}

void Unk_800BCA78::func_8011D234() {
    u32 i;

    for (i = 0; i < jitterCount; i++) {
        jitter[jitterIndex++] = randomSigned() * jitterScale;
        if (jitterIndex >= jitterCount) {
            jitterIndex = 0;
        }
    }
}

void Unk_800BCA78::func_8011D2D8() {
    jitter[jitterIndex++] = randomSigned() * jitterScale;
    if (jitterIndex >= jitterCount) {
        jitterIndex = 0;
    }
}

void Unk_800BCA78::vfunc12() {
    Unk_800BC6D0::vfunc12();
}

INCLUDE_RODATA("src/seg2/tu_E50C0", D_800BCAF0);

INCLUDE_RODATA("src/seg2/tu_E50C0", D_800BCAF4);

INCLUDE_RODATA("src/seg2/tu_E50C0", D_800BCAF8);

void Unk_800BCA78::vfunc11(Unk_800CAA20* handle) {
    Unk_800BC6D0::vfunc11(handle);
    func_80117E60(handle->unk3C, params);
    func_80118C3C(handle->unk3C, &D_800BCAF0, &D_800BCAF4, &D_800BCAF8);
}

void Unk_800BCA78::vfunc10() {
    Unk_800BC6D0::vfunc10();
}

void Unk_800BCA78::vfunc9() {
    Unk_800BC6D0::vfunc9();
}

void Unk_800BCA78::func_8011D410() {
}

s32 Unk_800BCA78::vfunc3(s32 dt) {
    if (next != NULL) {
        next->vfunc3(dt);
    }
    if (unk1C != 0 && unk0 == 0) {
        vfunc11(D_80129590->lists[5].func_8011C770(this));
    }
    return 0;
}

void Unk_800BCA78::vfunc2() {
    if (unk84 != NULL) {
        delete[] (u8*)unk84;
    }
    unk84 = NULL;
    Unk_800BC6D0::vfunc2();
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BCA78, _vt.12Unk_800BCA78)
Unk_800BCA78::~Unk_800BCA78() {
}
#else
INCLUDE_ASM("src/seg2/tu_E50C0", func_8011D4DC);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BCA78)
Unk_800BCA78::Unk_800BCA78() {
}
#else
INCLUDE_ASM("src/seg2/tu_E50C0", func_8011D500);
#endif

void Unk_800BCA78::vfunc8() {
}

void Unk_800BCA78::vfunc7() {
}
