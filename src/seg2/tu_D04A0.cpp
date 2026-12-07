#include "common.h"
#include "types/unk_800BB018.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800BC3F0.h"
#include "types/unk_800BC580.h"
#include "types/gol_world_entity.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_DDF60.h"

void Unk_800BB018::vfunc31(Vec3f* dir, Vec3f* up) {
    Unk_800B8BC8::vfunc31(dir, up);
    carried->obj->world->vfunc16(dir, up);
}

void Unk_800BB018::vfunc32(Vec3f* pos, s32 arg) {
    Unk_800B8BC8::vfunc32(pos, arg);
    if (carried != NULL) {
        carried->obj->world->vfunc3(pos);
    }
}

void Unk_800BB018::func_8010817C(Unk_800BC580* obj) {
    carried = obj;
}

Unk_800BB018::~Unk_800BB018() {
}

Unk_800BB018::Unk_800BB018() {
}

// Hands the carried object back to the factory; while its description has a count, it is released under
// the name "COLLIDE".
void Unk_800BB018::vfunc24() {
    char name[8];

    if (carried != NULL) {
        if (desc->unk90 != 0) {
            func_8000D2FC(name, desc->names[0][0]);
            func_8000D270(desc->names[0][0], "COLLIDE");
            carried->vfunc2();
            func_8000D2FC(desc->names[0][0], name);
        } else {
            carried->vfunc2();
        }
        D_801294E0->func_80115B80(carried);
        carried = NULL;
    }
    Unk_800B9300::vfunc24();
}

void Unk_800BB018::vfunc26(s32 dt) {
    Unk_800B9300::vfunc26(dt);
    obj->vfunc3(dt);
}

void Unk_800BB018::vfunc57() {
    Unk_800B9300::vfunc57();
    flags |= 0x100;
}

Unk_800BC580* Unk_800BB018::func_80108318() {
    return carried;
}

// The destructor's atlas name; the base destructor's asm name.
asm(".globl func_80108184\n.set func_80108184, _._12Unk_800BB018\n"
    ".set _._12Unk_800B9300, func_80101DDC\n");
