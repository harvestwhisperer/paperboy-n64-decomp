#include "common.h"
#include "types/unk_800050C0.h"

// The key function: while the constructor is a draft, the vtables stay asm and so does this
// (it matches).
#ifdef NON_MATCHING
Unk_800050E8* Unk_800050C0::func_80049150(s32 port) {
    return &this->paks[port];
}
#else
INCLUDE_ASM("src/main/tu_49D50", func_80049150);
INCLUDE_RODATA("src/main/tu_49D50", _vt.12Unk_800050C0);
#endif

s32 Unk_800050C0::func_80049168() {
    return 4;
}

// Detaches every port's file system and forgets the controller system.
void Unk_800050C0::func_80049170() {
    for (u32 i = 0; i < 4; i++) {
        this->paks[i].func_80049B50();
    }
    this->system = NULL;
    this->plugged = 0;
    this->companyCode = 0;
    this->gameCode = 0;
}

// Whether a pak is plugged into the port.
s32 Unk_800050C0::func_800491D0(s32 port) {
    return this->plugged & (1 << port);
}

void Unk_800050C0::func_800491E4() {
    this->system->pfsIsPlug(&this->plugged);
}

// Attaches to a controller system with the game's codes; each port's file system starts with
// its pak's presence.
void Unk_800050C0::func_80049208(N64ControllerSystem* system, u32 companyCode, s32 gameCode) {
    this->system = system;
    this->companyCode = companyCode;
    this->gameCode = gameCode;
    this->func_800491E4();
    for (u32 i = 0; i < 4; i++) {
        this->paks[i].func_80049CC4((Unk_800051A0_Sub*)this, i, this->plugged & (1 << i));
    }
}

Unk_800050C0::~Unk_800050C0() {
    this->func_80049170();
}

#ifdef NON_MATCHING
Unk_800050C0::Unk_800050C0() {  // differs: Unk_800051A0's constructor is inlined (in-class in its header); the ROM calls it
    this->system = NULL;
    this->plugged = 0;
    this->companyCode = 0;
    this->gameCode = 0;
}
#else
INCLUDE_ASM("src/main/tu_49D50", __12Unk_800050C0);
#endif

s32 Unk_800050C0::func_800493B0() {
    return this->gameCode;
}

u32 Unk_800050C0::func_800493BC() {
    return this->companyCode;
}

N64ControllerSystem* Unk_800050C0::func_800493C8() {
    return this->system;
}

s32 Unk_800050C0::func_800493D4() {
    return this->system != NULL;
}

#ifndef NON_MATCHING
// Unk_800050E8's local vtable and destructor, which the compiler makes with the constructor.
INCLUDE_RODATA("src/main/tu_49D50", _vt.12Unk_800050E8);

INCLUDE_ASM("src/main/tu_49D50", _._12Unk_800050E8);
#endif
