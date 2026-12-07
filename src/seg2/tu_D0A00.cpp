#include "common.h"
#include "types/unk_800BB290.h"
#include "types/unk_800B9300.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800BC580.h"
#include "types/unk_80001820.h"

static inline Unk_80001820* animOf(Unk_800B8BC8* o) {
    return o->obj->obj->animEntity;
}

#ifdef NON_MATCHING
// Puts the object where its leader is, facing the same way, in the same state.
void Unk_800BB290::vfunc4(s32 dt) {  // differs: the last copy's two pointer chains load in the other order
    Unk_800B9300* leader = (Unk_800B9300*)obj->parent;
    Vec3f pos = leader->pos;
    Vec3f dir;
    Vec3f up;

    obj->parent->vfunc30(&dir, &up);
    if ((s8)obj->state != (s8)leader->state) {
        obj->func_800FEFFC((s8)leader->state);
    }
    obj->vfunc31(&dir, &up);
    obj->vfunc32(&pos, 1);
    obj->animSpeed = ((Unk_800B9300*)obj->parent)->animSpeed;
    animOf(obj)->speed = animOf(leader)->speed;
}
#else
INCLUDE_ASM("src/seg2/tu_D0A00", func_80108620);
#endif

Unk_800BB290::~Unk_800BB290() {
}

Unk_800BB290::Unk_800BB290() {
    kind = 0x29;
    obj = NULL;
}

// Stops the object where it faces.
void Unk_800BB290::vfunc3() {
    Vec3f dir;
    Vec3f up;

    obj->vfunc30(&dir, &up);
    obj->vfunc34(&dir, 0.0f);
}

void Unk_800BB290::vfunc2(Unk_800BB200_Arg arg) {
    unkC = arg.p;
}

// The destructor's atlas name.
asm(".globl func_8010873C\n.set func_8010873C, _._12Unk_800BB290\n");
