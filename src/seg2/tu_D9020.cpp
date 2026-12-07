#include "common.h"
#include "types/unk_800BB9E8.h"
#include "types/unk_800B9300.h"

INCLUDE_ASM("src/seg2/tu_D9020", func_80110C40);

Unk_800BB9E8::~Unk_800BB9E8() {
}

Unk_800BB9E8::Unk_800BB9E8() {
    kind = 0x34;
    obj = NULL;
}

// Sets off along the object's direction at the speed of key 0x32; clears the probe.
void Unk_800BB9E8::vfunc3() {
    Vec3f vel;
    Vec3f dir;
    Vec3f up;

    obj->vfunc30(&dir, &up);
    vel = dir;
    speed = (s8)obj->func_80100FF0(0x32);
    obj->vfunc34(&vel, speed);
    probe.func_800EFE30();
}

void Unk_800BB9E8::vfunc2(Unk_800BB200_Arg arg) {
    unkC = arg.p;
}

void Unk_800BB9E8::func_8011127C(f32 speed) {
    this->speed = speed;
}

// The destructor's atlas name.
asm(".globl func_8011115C\n.set func_8011115C, _._12Unk_800BB9E8\n");
