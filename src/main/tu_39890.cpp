#include "common.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/scene/unk_80003140.h"
#include "src/main/tu_39890.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

void func_80038C90(s32 heapId) {
    D_80074080 = heapId;
}

INCLUDE_ASM("src/main/tu_39890", func_80038C9C);

INCLUDE_ASM("src/main/tu_39890", func_80038CCC);

INCLUDE_ASM("src/main/tu_39890", func_80038CFC);

INCLUDE_ASM("src/main/tu_39890", func_80038D20);

INCLUDE_ASM("src/main/tu_39890", func_80038D50);

INCLUDE_ASM("src/main/tu_39890", func_80038D80);

#ifdef NON_MATCHING
// differs: unverified draft (the vtable is still a stub)
void Unk_80003278::vfunc21(N64Camera* camera) {
    if (camera != NULL) {
        delete camera;
    }
}
#else
INCLUDE_ASM("src/main/tu_39890", func_80038DB0);
#endif

INCLUDE_ASM("src/main/tu_39890", func_80038DE0);

#ifdef NON_MATCHING
// differs: unverified draft (the vtable is still a stub)
void Unk_80003278::vfunc19(Unk_80003140* obj) {
    if (obj != NULL) {
        delete obj;
    }
}
#else
INCLUDE_ASM("src/main/tu_39890", func_80038E10);
#endif

INCLUDE_ASM("src/main/tu_39890", func_80038E40);

INCLUDE_ASM("src/main/tu_39890", func_80038E70);

INCLUDE_ASM("src/main/tu_39890", func_80038EA0);

INCLUDE_ASM("src/main/tu_39890", func_80038ED0);

INCLUDE_ASM("src/main/tu_39890", func_80038F00);

INCLUDE_ASM("src/main/tu_39890", func_80038F64);

INCLUDE_RODATA("src/main/tu_39890", D_800031C0);

INCLUDE_RODATA("src/main/tu_39890", D_80003270);

#ifndef NON_MATCHING
INCLUDE_RODATA("src/main/tu_39890", _vt.12Unk_80003278);
#endif

INCLUDE_ASM("src/main/tu_39890", func_80038FC8);

INCLUDE_ASM("src/main/tu_39890", func_80039038);

INCLUDE_ASM("src/main/tu_39890", func_8003909C);

INCLUDE_ASM("src/main/tu_39890", func_80039100);

#ifdef NON_MATCHING
// differs: unverified draft (the vtable is still a stub)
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
#else
INCLUDE_ASM("src/main/tu_39890", func_80039164);
#endif

INCLUDE_ASM("src/main/tu_39890", func_800391C8);

#ifdef NON_MATCHING
// differs: unverified draft (the vtable is still a stub)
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
#else
INCLUDE_ASM("src/main/tu_39890", func_8003922C);
#endif

INCLUDE_ASM("src/main/tu_39890", func_80039290);

INCLUDE_ASM("src/main/tu_39890", func_800392F4);

INCLUDE_ASM("src/main/tu_39890", func_80039358);

INCLUDE_ASM("src/main/tu_39890", func_800393BC);

#ifdef NON_MATCHING
// differs: defining the key function makes the compiler emit the vtable, still a stub here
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
