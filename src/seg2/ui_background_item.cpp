#include "common.h"
#include "types/unk_800B5968.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "types/track_obj_manager.h"
#include "src/seg2/track_obj_manager.h"

INCLUDE_RODATA("src/seg2/ui_background_item", D_800B5960);

void Unk_800B5968::focusOut() {
}

void Unk_800B5968::focusIn() {
}

INCLUDE_RODATA("src/seg2/ui_background_item", D_800B5968);

// The compiler's name for the vtable, until the atlas gives it.
asm(".globl _vt.12Unk_800B5968\n.set _vt.12Unk_800B5968, D_800B5968\n");

#ifdef NON_MATCHING
// differs: nothing but its name: the atlas row is func_800D71F0 until renamed _._12Unk_800B5968
asm(".globl func_800D71F0\n.set func_800D71F0, _._12Unk_800B5968\n");

Unk_800B5968::~Unk_800B5968() {
}
#else
INCLUDE_ASM("src/seg2/ui_background_item", func_800D71F0);
#endif

Unk_800B5968::Unk_800B5968() {
}

void Unk_800B5968::release() {
    UiElement::release();
}

void Unk_800B5968::advance(s32 steps) {
    obj->update(steps);
}

// Clears the screen to the colour of its properties, then draws.
s32 Unk_800B5968::render() {
    TrackObjManager* objs = gTrackObjManager;
    ColorRGBA color = *(ColorRGBA*)((ObjectRecord_Props7*)props)->color2;
    objs->setClearColor(color);
    UiElement::render();
    return 0;
}

void Unk_800B5968::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= 0x10000;
    obj->obj->animEntity->setAnim(0);
}

void Unk_800B5968::vfunc74() {
}

void Unk_800B5968::vfunc73() {
}

void Unk_800B5968::vfunc72() {
}

void Unk_800B5968::vfunc71() {
}

void Unk_800B5968::releaseUp() {
}

s32 Unk_800B5968::pressUp() {
    return 1;
}

void Unk_800B5968::releaseDown() {
}

s32 Unk_800B5968::pressDown() {
    return 1;
}

void Unk_800B5968::releaseLeft() {
}

void Unk_800B5968::releaseRight() {
}

s32 Unk_800B5968::pressLeft() {
    return 1;
}

s32 Unk_800B5968::pressRight() {
    return 1;
}

void Unk_800B5968::select() {
}
