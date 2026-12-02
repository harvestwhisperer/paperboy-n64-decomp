#include "common.h"
#include "types/audio.h"
#include "src/main/tu_40790.h"

INCLUDE_RODATA("src/main/tu_40790", D_800041F0);

Unk_80004100* Unk_800041F0::vfunc8() {
    return this->bank;
}

// Restarts a looping sound (after a pause).
void Unk_800041F0::func_8003FB9C() {
    if (this->flags & 4) {
        this->vfunc1(1);
    }
}

// Pauses: stops a one-shot sound; stops a looping one and marks it paused.
void Unk_800041F0::func_8003FBD8() {
    if (!(this->flags & 4)) {
        this->vfunc2();
    } else {
        MusHandleStop(this->handle, 0);
        this->flags |= 8;
    }
}

// Clears the playing flags once libmus has finished the effect.
void Unk_800041F0::func_8003FC3C() {
    if ((this->flags & 2) && MusHandleAsk(this->handle) <= 0) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~6;
    }
}

void Unk_800041F0::vfunc7(s32 priority) {
    this->priority = priority;
}

void Unk_800041F0::vfunc6(f32 pitch) {
    u32 i = (s32)(pitch * 1024.0f);
    if (i >= 0x800) {
        i = 0x7FF;
    }
    this->freqOffset = D_80074150[i];
    if (this->flags & 2) {
        MusHandleSetFreqOffset(this->handle, this->freqOffset);
    }
}

void Unk_800041F0::vfunc5(f32 pan) {
    if (this->bank->owner->unk0 & 4) {
        pan = 0.0f;
    }
    this->pan = (s32)(pan * 128.0f) + 0x80;
    if (this->pan < 0) {
        this->pan = 0;
    }
    if (this->pan > 0x100) {
        this->pan = 0x100;
    }
    MusHandleSetPan(this->handle, this->pan);
}

void Unk_800041F0::vfunc4(f32 volume) {
    this->volume = (s32)(volume * 128.0f);
    if (this->volume < 0) {
        this->volume = 0;
    }
    if (this->volume > 0x100) {
        this->volume = 0x100;
    }
    if (this->flags & 2) {
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->bank->vfunc11()->unkC));
    }
}

s32 Unk_800041F0::vfunc3() {
    return this->flags & 2;
}

void Unk_800041F0::vfunc2() {
    if (this->flags & 2) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~6;
    }
}

#ifdef NON_MATCHING
void Unk_800041F0::vfunc1(s32 loop) {  // differs: the stack argument is stored before the effect number is loaded into $a0
    s32 flags;
    if ((this->flags & 0xA) != 2) {
        MusFxBankSetSingle(this->bank->fxBank);
        MusPtrBankSetSingle(this->bank->ptrBank);
        s32 effect = this->effect;
        this->handle = MusStartEffect2(effect, this->volume, this->pan, 0, this->priority);
        MusHandleSetFreqOffset(this->handle, this->freqOffset);
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->bank->vfunc11()->unkC));
        MusHandleSetPan(this->handle, this->pan);
        flags = this->flags & ~8;
        this->flags = flags | 2;
        if (loop) {
            this->flags = flags | 6;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_40790", func_8003FE8C);
#endif

// Releases the voice: stops it and clears every flag.
void Unk_800041F0::func_8003FF80() {
    if (this->flags & 1) {
        this->vfunc2();
        this->flags = 0;
    }
}

void Unk_800041F0::func_8003FFC8(s32 effect) {
    this->flags = 1;
    this->volume = 0x80;
    this->pan = 0x80;
    this->effect = effect;
    this->freqOffset = 0.0f;
    this->priority = -1;
}

#ifdef NON_MATCHING
Unk_800041F0::~Unk_800041F0() {  // differs: matches; waits for the atlas to name it _._12Unk_800041F0 (and the vtable _vt.12Unk_800041F0)
    this->func_8003FF80();
}
#else
INCLUDE_ASM("src/main/tu_40790", func_8003FFF0);
#endif

#ifdef NON_MATCHING
Unk_800041F0::Unk_800041F0() {  // differs: matches; stores _vt.12Unk_800041F0, which the atlas still calls D_800041F0
    this->volume = 0x80;
    this->pan = 0x80;
    this->bank = NULL;
    this->next = NULL;
    this->flags = 0;
    this->freqOffset = 0.0f;
    this->priority = -1;
    this->effect = 0;
    this->handle = 0;
}
#else
INCLUDE_ASM("src/main/tu_40790", func_80040040);
#endif

Unk_80004100* Unk_800041F0::func_80040080() {
    return this->bank;
}

s32 Unk_800041F0::func_8004008C() {
    return this->flags & 1;
}

void Unk_800041F0::func_80040098(Unk_80004100* bank) {
    this->bank = bank;
}

void Unk_800041F0::func_800400A0(Unk_800041F0* next) {
    this->next = next;
}

Unk_800041F0* Unk_800041F0::func_800400A8() {
    return this->next;
}
