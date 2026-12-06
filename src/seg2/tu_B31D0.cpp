#include "common.h"
#include "types/unk_800EB370.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_B31D0.h"

// Walks the byte code's entries ([?][count][?][size][size bytes]) until `index` falls inside
// one; returns the entry's third byte and its size in `out`.
u8* Unk_800EAEE4::func_800EADF0(s32 index, s32* out) {
    u8* p = code;
    u8 n = p[1];
    u8 len;
    while (index >= n) {
        p += 3;
        len = *p;
        p++;
        p += len;
        n += p[1];
    }
    p += 2;
    *out = p[1];
    return p;
}

u8* Unk_800EAEE4::func_800EAE40(s32* out) {
    *out = code[1];
    return code;
}

#ifdef NON_MATCHING
Unk_800EAEE4::~Unk_800EAEE4() {  // differs: matches; needs its atlas name (_._12Unk_800EAEE4)
}
#else
INCLUDE_ASM("src/seg2/tu_B31D0", func_800EAE58);
#endif

Unk_800EAEE4::Unk_800EAEE4() {
    unk0 = 0;
    unk4 = 0xFF;
    unk5 = 0xFF;
    code = NULL;
    size = 0;
}

void Unk_800EAEE4::func_800EAE9C() {
    unk0 = 0;
    if (size != 0) {
        if (code != NULL) {
            delete[] code;
        }
        code = NULL;
        size = 0;
    }
}

void Unk_800EAEE4::func_800EAEE4(u32 size) {
    if (code != NULL) {
        delete[] code;
        code = NULL;
    }
    unk0 = 0x27;
    this->size = size;
    if (size != 0) {
        code = new u8[size];
    }
}

#ifdef NON_MATCHING
void Unk_800EB370::func_800EAF40() {  // differs: head loaded into a0 first; calls _._12Unk_800EAEE4 (func_800EAE58)
    Unk_800EB370_Node* node;
    while ((node = head) != NULL) {
        head = node->next;
        if (node->scriptsA != NULL) {
            for (u32 i = 0; i < node->countA; i++) {
                node->scriptsA[i].func_800EAE9C();
            }
            delete[] node->scriptsA;
        }
        if (node->scriptsB != NULL) {
            for (u32 i = 0; i < node->countB; i++) {
                node->scriptsB[i].func_800EAE9C();
            }
            delete[] node->scriptsB;
        }
        delete node;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B31D0", func_800EAF40);
#endif

static inline Unk_800EB370_Node* findOrAdd(Unk_800EB370* lib, const char* name) {
    Unk_800EB370_Node* node;
    for (node = lib->head; node != NULL; node = node->next) {
        if (func_8000D374(node->name, name) == 0) {
            break;
        }
    }
    if (node == NULL) {
        node = new Unk_800EB370_Node;
        memset(node, 0, sizeof(Unk_800EB370_Node));
        func_8000D2FC(node->name, name);
        node->next = lib->head;
        lib->head = node;
    }
    return node;
}

Unk_800EAEE4* Unk_800EB370::func_800EB098(const char* name, u32 count) {
    Unk_800EB370_Node* node = findOrAdd(this, name);
    if (node->countB == 0) {
        node->countB = count;
        node->scriptsB = new Unk_800EAEE4[count];
    }
    return node->scriptsB;
}

Unk_800EAEE4* Unk_800EB370::func_800EB19C(const char* name, u32 count) {
    Unk_800EB370_Node* node = findOrAdd(this, name);
    if (node->countA == 0) {
        node->countA = count;
        node->scriptsA = new Unk_800EAEE4[count];
    }
    return node->scriptsA;
}

Unk_800EB370_Node* Unk_800EB370::func_800EB2A0(const char* name) {
    return findOrAdd(this, name);
}

void Unk_800EB370::func_800EB33C() {
}

#ifdef NON_MATCHING
Unk_800EB370::~Unk_800EB370() {  // differs: matches; needs its atlas name (_._12Unk_800EB370)
    D_80128690 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B31D0", func_800EB344);
#endif

Unk_800EB370::Unk_800EB370() {
    head = NULL;
    D_80128690 = this;
}
