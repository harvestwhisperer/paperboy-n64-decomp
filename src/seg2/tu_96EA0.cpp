#include "common.h"
#include "src/seg2/tu_96EA0.h"
#include "src/seg2/tu_8BA90.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"
#include "types/unk_800F252C.h"

Unk_800B4960* D_801274C0 = NULL;

void* Unk_800B4960::vfunc1(Unk_800CEAC0* arg, s32 a2) {
    u8 a = arg->unk4C;
    u8 b = arg->unk4D;
    Unk_800F252C* obj = func_800F252C(unk48, arg);
    if ((obj->unk94 >> 5) & 1) {
        func_80100878(obj, a, b);
    }
    return obj;
}

void Unk_800B4960::func_800CEB28() {
    Unk_800B47B0::func_800CABF0();
}

void Unk_800B4960::func_800CEB44(const char* path, const char* name) {
    unk0 = D_80128710;
    unk48 = D_801286E0;
    func_800C4D2C(path, this, 0, 1);
}

Unk_800B4960::~Unk_800B4960() {
    D_801274C0 = NULL;
}

Unk_800B4960::Unk_800B4960() {
    unk48 = NULL;
    D_801274C0 = this;
}

void Unk_800B4960::func_800CEBF4(char* out) {
    func_8000D2FC(out, unk6C);
}

void Unk_800B4960::func_800CEC18(const char* name) {
    func_8000D2FC(unk6C, name);
}

void* Unk_800B4960::vfunc2() {
    return unk48;
}

Unk_800B4960* Unk_800B4960::func_800CEC40() {
    return D_801274C0;
}

// The atlas names of the destructor and the vtable until the atlas has the compiler's.
asm(".globl func_800CEB88\n.set func_800CEB88, _._12Unk_800B4960\n"
    ".set D_800B4960, _vt.12Unk_800B4960");
