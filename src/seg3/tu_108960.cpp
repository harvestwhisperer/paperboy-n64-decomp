#include "common.h"
#include "types/unk_8012C960.h"
#include "src/seg3/tu_108960.h"

// The drafts' destructor is the key function and emits the vtable itself.
#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/tu_108960", _vt.12Unk_8012C960);
#endif

// qsort order of event pointers by end time.
int func_80140630(const void* a, const void* b) {
    u32 ea = (*(Unk_8012C960**)a)->end;
    u32 eb = (*(Unk_8012C960**)b)->end;
    if (ea > eb) {
        return 1;
    }
    if (ea < eb) {
        return -1;
    }
    return 0;
}

// qsort order of event pointers by start time.
int func_80140668(const void* a, const void* b) {
    u32 sa = (*(Unk_8012C960**)a)->start;
    u32 sb = (*(Unk_8012C960**)b)->start;
    if (sa > sb) {
        return 1;
    }
    if (sa < sb) {
        return -1;
    }
    return 0;
}

void Unk_8012C960::vfunc6(Unk_801422F8* movie, Unk_8013F998* listener) {
    active = FALSE;
    if (listener != NULL) {
        listener->vfunc2(movie, this, this);
    }
}

void Unk_8012C960::vfunc5(Unk_801422F8* movie, Unk_8013F998* listener) {
    active = TRUE;
    if (listener != NULL) {
        listener->vfunc1(movie, this, this);
    }
}

void Unk_8012C960::vfunc4(GolRenderDevice*) {
}

void Unk_8012C960::vfunc3(GolRenderDevice*) {
}

void Unk_8012C960::vfunc2(s32) {
}

void Unk_8012C960::func_80140734() {
    name[0] = '\0';
    start = 0;
    end = 0;
    prev = NULL;
    next = NULL;
    active = FALSE;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012C960)
Unk_8012C960::~Unk_8012C960() {
    func_80140734();
}
#else
INCLUDE_ASM("src/seg3/tu_108960", _._12Unk_8012C960);
#endif

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__12Unk_8012C960; its vtable _vt.12Unk_8012C960)
Unk_8012C960::Unk_8012C960() {
    func_80140734();
}
#else
INCLUDE_ASM("src/seg3/tu_108960", __12Unk_8012C960);
#endif

s32 Unk_8012C960::func_801407D4() {
    return active;
}

u32 Unk_8012C960::func_801407E0() {
    return end - start;
}

u32 Unk_8012C960::func_801407F0() {
    return end;
}

u32 Unk_8012C960::func_801407FC() {
    return start;
}

void Unk_8012C960::func_80140808(Unk_8012C960* e) {
    next = e;
}

Unk_8012C960* Unk_8012C960::func_80140810() {
    return next;
}

void Unk_8012C960::func_8014081C(Unk_8012C960* e) {
    prev = e;
}

Unk_8012C960* Unk_8012C960::func_80140824() {
    return prev;
}
