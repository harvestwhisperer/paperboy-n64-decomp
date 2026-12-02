#include "common.h"
#include "types/audio.h"

INCLUDE_RODATA("src/main/tu_3F580", D_80004090);

Unk_80004100* Unk_80004090::vfunc4() {
    return this->bank;
}

// Recomputes the source for the listeners and passes the result to the voice.
void Unk_80004090::vfunc6(Unk_8003C700* listeners) {
    this->Unk_80003CE8::vfunc6(listeners);
    this->voice.vfunc4(this->outVolume);
    this->voice.vfunc5(this->outPan);
    this->voice.vfunc6(this->outPitch);
}

s32 Unk_80004090::vfunc3() {
    return this->voice.vfunc3();
}

void Unk_80004090::vfunc2() {
    this->voice.vfunc2();
}

void Unk_80004090::vfunc1(s32 loop) {
    this->voice.vfunc4(0.0f);
    this->voice.vfunc1(loop);
}

void Unk_80004090::func_8003EA5C() {
    this->voice.func_8003FF80();
}

// Resets the source and takes the voice for an effect.
void Unk_80004090::func_8003EA78(s32 effect) {
    this->outPan = 0.0f;
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
    this->volume = 1.0f;
    this->pitch = 1.0f;
    this->outVolume = 1.0f;
    this->outPitch = 1.0f;
    this->minDist2 = 8.0f;
    this->maxDist2 = 1024.0f;
    this->voice.func_8003FFC8(effect);
}

#ifdef NON_MATCHING
Unk_80004090::~Unk_80004090() {  // differs: matches; waits for the atlas to name it _._12Unk_80004090 (and the vtable _vt.12Unk_80004090)
    this->func_8003EA5C();
}
#else
INCLUDE_ASM("src/main/tu_3F580", func_8003EAE0);
#endif

#ifdef NON_MATCHING
Unk_80004090::Unk_80004090() {  // differs: matches; stores _vt.12Unk_80004090, which the atlas still calls D_80004090
    this->bank = NULL;
    this->next = NULL;
}
#else
INCLUDE_ASM("src/main/tu_3F580", func_8003EB34);
#endif

void Unk_80004090::func_8003EB78() {
    this->voice.func_8003FB9C();
}

void Unk_80004090::func_8003EB94() {
    this->voice.func_8003FBD8();
}

void Unk_80004090::func_8003EBB0() {
    this->voice.func_8003FC3C();
}

void Unk_80004090::vfunc5(s32 priority) {
    this->voice.vfunc7(priority);
}

s32 Unk_80004090::func_8003EBE8() {
    return this->voice.flags & 1;
}

void Unk_80004090::func_8003EBF4(Unk_80004100* bank) {
    this->bank = bank;
    this->voice.bank = bank;
}

void Unk_80004090::func_8003EC00(Unk_80004090* next) {
    this->next = next;
}

Unk_80004090* Unk_80004090::func_8003EC08() {
    return this->next;
}
