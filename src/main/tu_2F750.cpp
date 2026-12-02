#include "common.h"
#include "types/unk_80002C58.h"
#include "types/unk_80003460.h"
#include "types/unk_80003840.h"
#include "types/unk_800038F0.h"
#include "types/unk_80002B30.h"
#include "types/gol_file_parser.h"
#include "src/main/tu_2F750.h"
#include "src/main/tu_23450.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

INCLUDE_RODATA("src/main/tu_2F750", D_80002C40);

INCLUDE_ASM("src/main/tu_2F750", func_8002EB50);

INCLUDE_ASM("src/main/tu_2F750", func_8002EE10);

INCLUDE_ASM("src/main/tu_2F750", func_8002F21C);

INCLUDE_ASM("src/main/tu_2F750", func_8002F530);

INCLUDE_ASM("src/main/tu_2F750", func_8002F868);

INCLUDE_ASM("src/main/tu_2F750", func_8002FCB4);

INCLUDE_ASM("src/main/tu_2F750", func_8002FF7C);

// The largest display-list size any used entry of `set` needs: 16 plus, per command word,
// 1 (triangles), (n + 1) / 2 (type 1), 35 (material), 2 (type 5), 1 (end).
#ifdef NON_MATCHING
void Unk_80002C58::func_800300CC(Unk_800300CC* set) {  // differs: register allocation (the count and the pointers swap registers)
    u32 i;
    maxDlSize = 0;
    for (i = 0; i < set->count; i++) {
        u32 n = 0x10;
        if (set->items[i].unk0 == 0) {
            continue;
        }
        u32* p = unk20;
        u32* end = p + unk1C;
        u32 cmd;
        while (p < end) {
            cmd = *p;
            switch (cmd & 0x70000000) {
                case 0:
                    n += 1;
                    break;
                case 0x10000000:
                    cmd >>= 16;
                    n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                    break;
                case 0x40000000:
                    n += 35;
                    break;
                case 0x50000000:
                    n += 2;
                    break;
                case 0x60000000:
                    p = end;
                    n += 1;
                    continue;
            }
            p++;
        }
        if (maxDlSize < n) {
            maxDlSize = n;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_2F750", func_800300CC);
#endif

// The display-list size the command list needs (see func_800300CC).
#ifdef NON_MATCHING
u32 Unk_80002C58::func_800301C4(s32 unused, u32 count) {  // differs: register allocation (count and pointer swap registers)
    u32 n = 0x10;
    u32* p = unk20;
    u32* end = p + unk1C;
    u32 cmd;
    while (p < end) {
        cmd = *p;
        switch (cmd & 0x70000000) {
            case 0:
                n += 1;
                break;
            case 0x10000000:
                cmd >>= 16;
                n += ((cmd & 0xFFF) >> 1) + (cmd & 1);
                break;
            case 0x40000000:
                n += 35;
                break;
            case 0x50000000:
                n += 2;
                break;
            case 0x60000000:
                p = end;
                n += 1;
                continue;
        }
        p++;
    }
    return n;
}
#else
INCLUDE_ASM("src/main/tu_2F750", func_800301C4);
#endif

void Unk_80002C58::vfunc6(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    func_8004B3BC(D_80070B20);
    Unk_80003840* v = new Unk_80003840;
    vertices = v;
    unkC = v;
    func_8004B390();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    vertices->vfunc2(file);
}

void Unk_80002C58::vfunc5(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    func_8004B3BC(D_80070B20);
    Unk_80002B30* v = new Unk_80002B30;
    vertices = v;
    unkC = v;
    func_8004B390();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    vertices->vfunc2(file);
}

void Unk_80002C58::vfunc4(GolFileParser* file) {
    if (vertices != NULL) {
        file->parseError(0x12);
    }
    func_8004B3BC(D_80070B20);
    Unk_80003460* v = new Unk_80003460;
    vertices = v;
    unkC = v;
    func_8004B390();
    if (vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    vertices->vfunc2(file);
}

void Unk_80002C58::vfunc10() {
    if (vertices != NULL) {
        vertices->vfunc4();
        delete vertices;
        vertices = NULL;
        unkC = NULL;
    }
    dlSize = 0;
    GolModelBase::vfunc10();
}

void func_80030510(Unk_80002C58* self, GolRenderDevice* ctx, u16 type, s32 vertexCount,
                   s32 faceCount, u32 commandCount, u32 materialCount) {
    if (self->unk20 != NULL) {
        self->vfunc10();
    }
    if (materialCount != 0) {
        self->materialTable.func_80021808(ctx, materialCount);
    }
    func_8004B3BC(D_80070B20);
    switch (type) {
        case 1:
            self->vertices = new Unk_80003460;
            break;
        case 2:
            self->vertices = new Unk_80003840;
            break;
        case 3:
            self->vertices = new Unk_800038F0;
            break;
        default:
            __assert(D_80002C40, NULL, 0, NULL);
            break;
    }
    self->unkC = self->vertices;
    func_8004B390();
    if (self->vertices == NULL) {
        __assert(D_80002C40, NULL, 0, NULL);
    }
    func_800239C0(self, faceCount, commandCount);
    self->vertices->vfunc3(vertexCount);
    self->maxDlSize = 0;
}

void Unk_80002C58::vfunc8(GolRenderDevice* ctx, const char* path, GolFileParser* file) {
    if (unk20 != NULL) {
        vfunc10();
    }
    GolModelBase::vfunc8(ctx, path, file);
    if (vertices != NULL) {
        vfunc15(&unk24, &unk30, unk40);
    }
    dlSize = func_800301C4(0, unk1C);
}

#ifdef NON_MATCHING
Unk_80002C58::~Unk_80002C58() {  // differs: none known; its atlas row is still func_80030740
    Unk_80002C58::vfunc10();
}
#else
INCLUDE_ASM("src/main/tu_2F750", func_80030740);

// The compiler's names for the destructor and the vtable until the atlas has them.
asm(".globl _._12Unk_80002C58\n.set _._12Unk_80002C58, func_80030740\n"
    ".set D_80002C58, _vt.12Unk_80002C58");
#endif

Unk_80002C58::Unk_80002C58() {
    vertices = NULL;
    dlSize = 0;
    maxDlSize = 0;
}

GdbVertexArray* Unk_80002C58::func_800307C8() {
    return vertices;
}

u32 Unk_80002C58::func_800307D4() {
    return maxDlSize;
}

u32 Unk_80002C58::func_800307E0() {
    return dlSize;
}
