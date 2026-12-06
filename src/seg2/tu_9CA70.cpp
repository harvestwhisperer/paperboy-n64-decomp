#include "common.h"
#include "types/unk_800B55D8.h"
#include "types/input/input_device.h"
#include "src/seg2/tu_9CA70.h"

const s32 D_800B55C0[6] = { 0, 2, 4, 1, 3, 5 };

static inline void Unk_800B55D8_set44(Unk_800B55D8* self, s32 i, Unk_800B55D8_Sub v) {
    self->unk44[i].unk0 = v.unk0;
    self->unk44[i].unk4 = v.unk4;
}

void Unk_800B55D8::func_800D4690(Unk_800B55D8_Sub* src) {
    for (s32 i = 0; i < 2; i++) {
        Unk_800B55D8_set44(this, i, src[i]);
    }
}

void Unk_800B55D8::func_800D46D8(s32 i, Unk_800B55D8_Sub v) {
    unk44[i].unk0 = v.unk0;
    unk44[i].unk4 = v.unk4;
}

static inline void Unk_800B55D8_set34(Unk_800B55D8* self, s32 i, Unk_800B55D8_Sub v) {
    self->unk34[i].unk0 = v.unk0;
    self->unk34[i].unk4 = v.unk4;
}

void Unk_800B55D8::func_800D46F8(Unk_800B55D8_Sub* src) {
    for (s32 i = 0; i < 2; i++) {
        Unk_800B55D8_set34(this, i, src[i]);
    }
}

void Unk_800B55D8::func_800D4740(s32 i, Unk_800B55D8_Sub v) {
    unk34[i].unk0 = v.unk0;
    unk34[i].unk4 = v.unk4;
}

#ifdef NON_MATCHING
static inline void Unk_800B55D8_setMaps(Unk_800B55D8* self, s32 i, u16* buttons, u16* axes) {
    self->maps[i].buttons = buttons;
    self->maps[i].axes = axes;
}

void Unk_800B55D8::func_800D4760(Unk_800B55D8_Maps* src) {  // differs: one pointer for both fields; ROM keeps two offsets added to this
    for (s32 i = 0; i < 3; i++) {
        Unk_800B55D8_setMaps(this, i, src[i].buttons, src[i].axes);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_9CA70", func_800D4760);
#endif

#ifdef NON_MATCHING
void Unk_800B55D8::func_800D47B0(s32 i, u16* buttons, u16* axes) {  // differs: ROM copies the element address to a second register
    maps[i].buttons = buttons;
    maps[i].axes = axes;
}
#else
INCLUDE_ASM("src/seg2/tu_9CA70", func_800D47B0);
#endif

#ifdef NON_MATCHING
void Unk_800B55D8::func_800D47C8(Unk_80004458_Entry* e, u16 value) {  // differs: addu operand order (map + offset)
    s32 button = (u16)e->unk4;
    ((InputDevice*)e->unk0)->func_80041834()[button] = value;
}
#else
INCLUDE_ASM("src/seg2/tu_9CA70", func_800D47C8);
#endif

#ifdef NON_MATCHING
u16 Unk_800B55D8::func_800D4808(Unk_80004458_Entry* e) {  // differs: addu operand order (map + offset)
    s32 button = (u16)e->unk4;
    return ((InputDevice*)e->unk0)->func_80041834()[button];
}
#else
INCLUDE_ASM("src/seg2/tu_9CA70", func_800D4808);
#endif

s32 Unk_800B55D8::func_800D483C(Unk_80004458_Entry* e) {
    s32 button = (u16)e->unk4;
    if (button == -1) {
        return button;
    }
    if (e->unkC != 0) {
        return button;
    }
    return button + 1;
}

u16* Unk_800B55D8::func_800D4868(Unk_80004458_Entry* e) {
    s32 button = (u16)e->unk4;
    return &((InputDevice*)e->unk0)->func_80041834()[button];
}

Unk_800B55D8::~Unk_800B55D8() {
    queue.Unk_80004458::vfunc6();
}

Unk_800B55D8::Unk_800B55D8() {
    unk5C = 0;
    unk60 = 0;
    queue.Unk_80004458::vfunc5(8);
}

// The atlas's names for the destructor and constructor until it has the compiler's.
asm(".globl func_800D4898\n.set func_800D4898, _._12Unk_800B55D8\n"
    ".globl func_800D48F4\n.set func_800D48F4, __12Unk_800B55D8\n");
