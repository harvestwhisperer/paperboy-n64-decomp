#include "common.h"
#include "types/unk_800F537C.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B8BC8.h"
#include "types/game.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_8E850.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_4BF90.h"

// Adds an empty description (in the heap D_801258DC when there is one) and returns it.
Unk_800C79C0* Unk_800F537C::func_800F4BC0() {
    if (count + 1 >= capacity) {
        Unk_800C79C0** grown = new Unk_800C79C0*[capacity + 20];
        if (capacity != 0) {
            memcpy(grown, descs, capacity * sizeof(Unk_800C79C0*));
            if (descs != NULL) {
                delete[] descs;
            }
        }
        memset(&grown[capacity], 0, 20 * sizeof(Unk_800C79C0*));
        descs = grown;
        capacity += 20;
    }
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] == NULL) {
            break;
        }
    }
    descs[i] = NULL;
    if (D_801258DC != 0) {
        func_8004B3BC(D_801258DC);
        descs[i] = new Unk_800C79C0;
        func_8004B390();
    }
    if (descs[i] == NULL) {
        descs[i] = new Unk_800C79C0;
    }
    descs[i]->index = i;
    count++;
    descs[i]->func_800F4AC4();
    return descs[i];
}

#ifdef NON_MATCHING
void Unk_800F537C::func_800F4D48() {  // differs: the ROM allocates a 0x18-byte frame
}
#else
INCLUDE_ASM("src/seg2/tu_BCFA0", func_800F4D48);
#endif

void Unk_800F537C::func_800F4D54(Unk_800C79C0* desc) {
    desc->func_800F4A8C();
    descs[desc->index] = NULL;
    delete desc;
    count--;
}

// The object of the description `name` whose unk64 is `key`.
Unk_800B8BC8* Unk_800F537C::func_800F4DB8(const char* name, s8 key) {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            Unk_800B8BC8* obj = descs[i]->head;
            while (1) {
                if (obj == NULL) {
                    break;
                }
                if (obj->unk64 == key) {
                    return obj;
                }
                obj = obj->next;
            }
        }
    }
    return NULL;
}

// The `n`th object of the description `name`.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800F537C::func_800F4E70(const char* name, s32 n) {  // differs: the inner loop is rotated; the ROM tests a copy of n at the top
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            Unk_800B8BC8* obj = descs[i]->head;
            while (n-- != 0) {
                obj = obj->next;
            }
            return obj;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_BCFA0", func_800F4E70);
#endif

s32 Unk_800F537C::func_800F4F24(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            break;
        }
    }
    return descs[i]->kind;
}

s32 Unk_800F537C::func_800F4FB4(const char* name) {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

u32 Unk_800F537C::func_800F5034(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            break;
        }
    }
    return i;
}

// The `n`th description (from 0).
Unk_800C79C0* Unk_800F537C::func_800F50B4(s32 n) {
    s32 k = 0;
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL) {
            if (k == n) {
                break;
            }
            k++;
        }
    }
    return descs[i];
}

Unk_800C79C0* Unk_800F537C::func_800F5108(s32 i) {
    return descs[i];
}

// The description `name`; the last one if there is none.
Unk_800C79C0* Unk_800F537C::func_800F5120(const char* name) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && func_8000D374(descs[i]->name, name) == 0) {
            break;
        }
    }
    if (i >= capacity) {
        i = capacity - 1;
    }
    return descs[i];
}

Unk_800C79C0* Unk_800F537C::func_800F51C4(s32 unk64) {
    u32 i;
    for (i = 0; i < capacity; i++) {
        if (descs[i] != NULL && descs[i]->unk64 == unk64) {
            break;
        }
    }
    return descs[i];
}

// Copies `src` to `dst` in lower case.
#ifdef NON_MATCHING
void func_800F5218(char* dst, const char* src) {  // differs: the ROM turns the tail call into a jump to the top (no frame)
    if (*src != '\0') {
        *dst = (u8)*src - 'A' < 26u ? *src + ('a' - 'A') : *src;
        return func_800F5218(dst + 1, src + 1);
        return;
    }
    *dst = '\0';
}
#else
INCLUDE_ASM("src/seg2/tu_BCFA0", func_800F5218);
#endif

void Unk_800F537C::func_800F5254() {
    for (u32 i = 0; i < capacity; i++) {
        if (descs[i] != NULL) {
            func_800F4D54(descs[i]);
        }
    }
    if (descs != NULL) {
        delete[] descs;
    }
    descs = NULL;
    capacity = 0;
}

void Unk_800F537C::func_800F52D8(const char* name, s32 arg) {
    func_800C6470(name, arg);
}

// Reads the descriptions `name` from the directory `dir`.
void Unk_800F537C::func_800F52F8(const char* dir, const char* name, s32 arg) {
    Unk_800CB930* cwd = D_801272F0;
    cwd->func_800CB804(dir);
    func_800C6470(name, arg);
    cwd->func_800CB780();
}

asm(".globl func_800F5350\n.set func_800F5350, _._12Unk_800F537C\n");
Unk_800F537C::~Unk_800F537C() {
    D_80128710 = NULL;
}

Unk_800F537C::Unk_800F537C() {
    D_80128710 = this;
    count = 0;
    capacity = 0;
    descs = NULL;
}
