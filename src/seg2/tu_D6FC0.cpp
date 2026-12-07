#include "common.h"
#include "types/unk_800BB840.h"
#include "types/unk_800B9300.h"

// Stops the object; one with flags bit 16 is stood upright, keeping its heading.
void Unk_800BB840::vfunc3() {
    static const Vec3f worldUp = { 0.0f, 0.0f, 1.0f };
    Vec3f vel;
    Vec3f dir;
    Vec3f side;
    Vec3f up;

    memset(&vel, 0, sizeof(vel));
    obj->vfunc34(&vel, 0.0f);
    if (*(u16*)&obj->flags & 1) {
        up = worldUp;
        obj->vfunc30(&dir, &side);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        obj->vfunc31(&dir, &side);
    }
}

Unk_800BB840::~Unk_800BB840() {
}

Unk_800BB840::Unk_800BB840() {
    kind = 0x2A;
    obj = NULL;
}

void Unk_800BB840::vfunc4(s32 dt) {
    Vec3f vel;

    memset(&vel, 0, sizeof(vel));
    obj->vfunc34(&vel, 0.0f);
}

// The destructor's atlas name.
asm(".globl func_8010ED08\n.set func_8010ED08, _._12Unk_800BB840\n");
