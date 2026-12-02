#include "common.h"
#include "types/unk_80002AC8.h"
#include "src/main/tu_2EBF0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_E8FD0.h"

// Sets the heap the texture arrays are allocated from.
void func_8002DFF0(s32 heapId) {
    D_80072BF0 = heapId;
}

UNK Unk_80002AC8::vfunc6() {
    func_8012110C(this);
}

UNK Unk_80002AC8::vfunc5() {
    if (count != 0) {
        for (u32 i = 0; i < count; i++) {
            TiledSurface* t = (Unk_80002A78*)(i * sizeof(Unk_80002A78) + (u32)textures);
            if (t->flags & 1) {
                t->vfunc7();
            }
        }
    }
}

Unk_80002A78* Unk_80002AC8::vfunc9(u32 index) {
    return &textures[index];
}

void Unk_80002AC8::vfunc3() {
    if (textures != NULL) {
        delete[] textures;
        textures = NULL;
    }
    func_8012100C(this);
}

void Unk_80002AC8::vfunc4() {
    func_8004B3BC(D_80072BF0);
    textures = new Unk_80002A78[count];
    func_8004B390();
    if (textures == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

#ifdef NON_MATCHING
Unk_80002AC8::~Unk_80002AC8() {  // differs: the base destructor is the seg2 class's _._12Unk_800BCE78
    Unk_80002AC8::vfunc3();
}

Unk_80002AC8::Unk_80002AC8() {  // differs: the base constructor is the seg2 class's __12Unk_800BCE78
    textures = NULL;
}
#else
INCLUDE_ASM("src/main/tu_2EBF0", _._12Unk_80002AC8);

INCLUDE_ASM("src/main/tu_2EBF0", __12Unk_80002AC8);
#endif
