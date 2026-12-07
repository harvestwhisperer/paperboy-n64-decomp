#include "common.h"
#include "types/animation_motion.h"

INCLUDE_RODATA("src/seg2/tu_D85A0", sAnimationMotionUp);

INCLUDE_ASM("src/seg2/tu_D85A0", update__15AnimationMotionl);

INCLUDE_ASM("src/seg2/tu_D85A0", begin__15AnimationMotion);

// The vtable stays asm while its key function (vfunc3) is.
INCLUDE_RODATA("src/seg2/tu_D85A0", _vt.15AnimationMotion);

AnimationMotion::~AnimationMotion() {
}

AnimationMotion::AnimationMotion() {
    kind = 0x28;
    obj = NULL;
}
