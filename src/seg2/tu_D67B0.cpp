#include "common.h"
#pragma implementation "unk_800BB740.h"
#include "types/unk_800BB740.h"
#include "types/unk_800B9300.h"
#include "src/main/tu_E2C0.h"

Unk_800BB740::~Unk_800BB740() {
}

// The inline tail, emitted after the vtable (and its literals after it) in reverse order.
inline void Unk_800BB740::func_8010E608(f32 rate) {
    this->rate = rate;
}

// Starts from the object's direction; the rate is key 0x33 (in sixteenths of pi) or 2 pi.
inline void Unk_800BB740::vfunc3() {
    Vec3f dir;
    Vec3f up;

    obj->vfunc30(&dir, &up);
    dir0 = dir;
    angle = 0.0f;
    if (obj->func_80101078(0x33)) {
        rate = (s8)obj->func_80100FF0(0x33) * 0.19634955f;
    } else {
        rate = 6.2831855f;
    }
}

// Turns the start direction about the vertical by the angle so far.
inline void Unk_800BB740::vfunc4(s32 dt) {
    Vec3f dir;
    Vec3f axis;

    angle += rate * dt * 0.001f;
    while (angle >= 6.2831855f) {
        angle -= 6.2831855f;
    }
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    func_8000E884(&dir0, &dir, &axis, angle);
    obj->vfunc34(&dir, 0.0f);
    obj->vfunc31(&dir, &axis);
}

inline Unk_800BB740::Unk_800BB740() {
    kind = 0x2B;
    obj = NULL;
    rate = 1.0f;
}

// The atlas names of the constructor and destructor.
asm(".globl func_8010E3D0\n.set func_8010E3D0, _._12Unk_800BB740\n"
    ".globl func_8010E3F4\n.set func_8010E3F4, __12Unk_800BB740\n");
