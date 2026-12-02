#include "common.h"
#include "types/unk_80002BC8.h"
#include "src/main/tu_2F430.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

void Unk_80002BC8::vfunc7(u32 index) {
    materials[index].func_8002EB08();
}

GolMaterial* Unk_80002BC8::vfunc11(u32 index) {
    return &materials[index];
}

// Sets the heap the material arrays are allocated from.
void func_8002E874(s32 heapId) {
    D_80072C00 = heapId;
}

void Unk_80002BC8::vfunc3() {
    if (materials != NULL) {
        delete[] materials;
        materials = NULL;
    }
    Unk_800BD150::vfunc3();
}

void Unk_80002BC8::vfunc5() {
    func_80121E50();
}

void Unk_80002BC8::vfunc4() {
    for (u32 i = 0; i < count; i++) {
        materials[i].func_8002EB00();
    }
}

void Unk_80002BC8::vfunc6() {
    func_8004B3BC(D_80072C00);
    materials = new Unk_80002C28[count];
    if (materials == NULL) {
        __assert("", NULL, 0, NULL);
    }
    func_8004B390();
}

// The vtable D_80002BC8 is the compiler's _vt.12Unk_80002BC8.
#ifdef NON_MATCHING
Unk_80002BC8::~Unk_80002BC8() {  // differs: none; its atlas row is still func_8002EA58
    Unk_80002BC8::vfunc3();
}
#else
INCLUDE_ASM("src/main/tu_2F430", func_8002EA58);

// The compiler's names for the destructor and the vtable until the atlas has them.
asm(".globl _._12Unk_80002BC8\n.set _._12Unk_80002BC8, func_8002EA58\n"
    ".set D_80002BC8, _vt.12Unk_80002BC8");
#endif

Unk_80002BC8::Unk_80002BC8() {
    materials = NULL;
}
