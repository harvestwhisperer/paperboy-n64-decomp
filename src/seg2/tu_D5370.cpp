#include "common.h"
#include "types/unk_8010D22C.h"
#include "types/unk_800BB250.h"
#include "types/unk_800BB290.h"
#include "types/unk_800BB328.h"
#include "types/unk_8010D8D4.h"
#include "types/unk_800BB4B0.h"
#include "types/unk_800BB598.h"
#include "types/unk_800BB5E0.h"
#include "types/unk_800BB640.h"
#include "types/unk_800BB688.h"
#include "types/unk_800BB6C0.h"
#include "types/unk_800BB700.h"
#include "types/unk_800BB740.h"
#include "types/unk_800BB7B8.h"
#include "types/unk_800BB7F0.h"
#include "types/unk_800BB840.h"
#include "types/unk_800BB8A0.h"
#include "types/unk_800BB930.h"
#include "types/unk_800BB998.h"
#include "types/unk_800BB9E8.h"
#include "src/seg2/tu_D5370.h"

Unk_8010D22C* D_80129020 = NULL;

// Makes the behaviour of `kind` for `obj` (NULL for an unknown kind).
Unk_800BB200* Unk_8010D22C::func_8010CF90(s32 kind, Unk_800B9300* obj) {
    Unk_800BB200* b;

    switch (kind) {
        case 0x2C:
            b = new Unk_800BB250;
            break;
        case 0x28:
            b = new Unk_800BB998;
            break;
        case 0x29:
            b = new Unk_800BB290;
            break;
        case 0x32:
            b = new Unk_800BB328;
            break;
        case 0x33:
            b = new Unk_80109328;
            break;
        case 0x34:
            b = new Unk_800BB9E8;
            break;
        case 0x3A:
            b = new Unk_800BB4B0;
            break;
        case 0x39:
            b = new Unk_800BB598;
            break;
        case 0x31:
            b = new Unk_8010D8D4;
            break;
        case 0x38:
            b = new Unk_800BB5E0;
            break;
        case 0x3C:
            b = new Unk_800BB640;
            break;
        case 0x36:
            b = new Unk_800BB688;
            break;
        case 0x2E:
            b = new Unk_800BB8A0;
            break;
        case 0x37:
            b = new Unk_800BB6C0;
            break;
        case 0x3B:
            b = new Unk_800BB700;
            break;
        case 0x2B:
            b = new Unk_800BB740;
            break;
        case 0x35:
            b = new Unk_800BB7B8;
            break;
        case 0x44:
            b = new Unk_800BB7F0;
            break;
        case 0x2A:
            b = new Unk_800BB840;
            break;
        case 0x30:
            b = new Unk_800BB930;
            break;
        case 0x27:
        default:
            return NULL;
    }
    b->vfunc1(kind, obj);
    return b;
}

void Unk_8010D22C::func_8010D1F4() {
    D_80129020 = NULL;
}

Unk_8010D22C::~Unk_8010D22C() {
    D_80129020 = NULL;
}

Unk_8010D22C::Unk_8010D22C() {
    D_80129020 = this;
}

// Deletes a behaviour.
void Unk_8010D22C::func_8010D23C(Unk_800BB200* behaviour) {
    behaviour->func_80108398();
    delete behaviour;
}

void Unk_8010D22C::func_8010D274() {
}

// The destructor's atlas name.
asm(".globl func_8010D200\n.set func_8010D200, _._12Unk_8010D22C\n");
