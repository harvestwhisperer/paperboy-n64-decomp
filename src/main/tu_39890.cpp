#include "common.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/scene/unk_80003140.h"
#include "types/scene/unk_800031C0.h"
#include "types/render/unk_80003560.h"
#include "types/surface/tiled_surface.h"
#include "types/unk_80003AD8.h"
#include "types/unk_800034F8.h"
#include "types/unk_80002BC8.h"
#include "types/unk_80002C58.h"
#include "types/unk_800BCC90.h"
#include "types/unk_80002A08.h"
#include "types/unk_80002AC8.h"
#include "types/unk_800029A8.h"
#include "src/main/tu_39890.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

// Unk_800031C0's vtable: tu_38BD0 emits it (its key function), at the end of its .rodata.
INCLUDE_RODATA("src/main/tu_39890", D_800031C0);
asm(".globl _vt.12Unk_800031C0\n.set _vt.12Unk_800031C0, D_800031C0");

void func_80038C90(s32 heapId) {
    D_80074080 = heapId;
}

// Slots 15-27 delete what slots 2-14 create, in the same order.

void Unk_80003278::vfunc27(Unk_800029A8* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc26(Unk_80002AC8* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc25(Unk_800031C0* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc24(Unk_80002A08* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc23(Unk_80002A78* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc22(Unk_80003560* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc21(N64Camera* camera) {
    if (camera != NULL) {
        delete camera;
    }
}

void Unk_80003278::vfunc20(Unk_800BCC90* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc19(Unk_80003140* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc18(Unk_80002C58* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc17(Unk_80002BC8* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc16(Unk_800034F8* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

void Unk_80003278::vfunc15(Unk_80003AD8* obj) {
    if (obj != NULL) {
        delete obj;
    }
}

// Slots 2-14 create the platform's objects with the platform heap; a failed allocation asserts.

Unk_800029A8* Unk_80003278::vfunc14() {
    Unk_800029A8* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_800029A8;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80002AC8* Unk_80003278::vfunc13() {
    Unk_80002AC8* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80002AC8;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_800031C0* Unk_80003278::vfunc12() {
    Unk_800031C0* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_800031C0;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80002A08* Unk_80003278::vfunc11() {
    Unk_80002A08* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80002A08;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80002A78* Unk_80003278::vfunc10() {
    Unk_80002A78* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80002A78;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80003560* Unk_80003278::vfunc9() {
    Unk_80003560* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80003560;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

N64Camera* Unk_80003278::vfunc8() {
    N64Camera* camera;

    func_8004B3BC(D_80074080);
    camera = new N64Camera;
    func_8004B390();
    if (camera == NULL) {
        __assert("", 0, 0, 0);
    }
    return camera;
}

Unk_800BCC90* Unk_80003278::vfunc7() {
    Unk_800BCC90* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_800BCC90;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80003140* Unk_80003278::vfunc6() {
    Unk_80003140* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80003140;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80002C58* Unk_80003278::vfunc5() {
    Unk_80002C58* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80002C58;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80002BC8* Unk_80003278::vfunc4() {
    Unk_80002BC8* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80002BC8;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_800034F8* Unk_80003278::vfunc3() {
    Unk_800034F8* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_800034F8;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

Unk_80003AD8* Unk_80003278::vfunc2() {
    Unk_80003AD8* obj;

    func_8004B3BC(D_80074080);
    obj = new Unk_80003AD8;
    func_8004B390();
    if (obj == NULL) {
        __assert("", 0, 0, 0);
    }
    return obj;
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .balign 8\n.popsection\n"); // the vtable's alignment (the compiler's .align 3)
INCLUDE_RODATA("src/main/tu_39890", _vt.12Unk_80003278);
#endif

#ifdef NON_MATCHING
// The draw state the platform embeds.
// differs: none; it is the key function, so it emits the vtable and the implicit destructors,
// which gen_c --check cannot see as defined while D_800031C0 (tu_38BD0's) is a stub here
Unk_800025D0* Unk_80003278::vfunc1() {
    return &this->drawState;
}
#else
INCLUDE_ASM("src/main/tu_39890", func_80039420);
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/tu_39890", D_80003360);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("src/main/tu_39890", _._12Unk_80003278);
#endif

#ifndef NON_MATCHING
INCLUDE_ASM("src/main/tu_39890", func_8003947C);
#endif
