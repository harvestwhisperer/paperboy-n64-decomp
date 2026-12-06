#include "common.h"
#include "types/unk_800F1F80.h"
#include "types/unk_800F1B78.h"
#include "src/main/tu_4BF90.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_BA020.h"

// Makes an object in the next slot (growing the list by 20) and gives it `arg`.
Unk_800F1B78* Unk_800F1F80::func_800F1C40(Unk_800C79C0* desc) {
    if (count >= capacity) {
        Unk_800F1B78** grown = new Unk_800F1B78*[capacity + 20];
        if (capacity != 0) {
            memcpy(grown, items, capacity * sizeof(Unk_800F1B78*));
            if (items != NULL) {
                delete[] items;
            }
        }
        items = grown;
        capacity += 20;
    }
    func_8004B3BC(D_801286D4);
    Unk_800F1B78* obj = NULL;
    if (D_801258DC != 0) {
        func_8004B3BC(D_801258DC);
        obj = new Unk_800F1B78;
        func_8004B390();
    }
    if (obj == NULL) {
        obj = new Unk_800F1B78;
    }
    func_8004B390();
    obj->index = count;
    items[count] = obj;
    items[count]->desc = desc;
    count++;
    return obj;
}

// The object's rank among those whose func_800F15D8 is set (0xFF if absent).
u8 Unk_800F1F80::func_800F1D78(Unk_800F1B78* obj) {
    u8 rank = 0xFF;
    for (u32 i = 0; i < count; i++) {
        if (items[i]->func_800F15D8()) {
            rank++;
        }
        if (items[i] == obj) {
            return rank;
        }
    }
    return 0xFF;
}

#ifdef NON_MATCHING
// Frees an object and its slot; the count drops over free slots at the end.
void Unk_800F1F80::func_800F1E1C(Unk_800F1B78* obj) {  // differs: matches; needs _._12Unk_800F1B78
    items[obj->index] = NULL;
    obj->func_800F0D10();
    delete obj;
    u32 n = count;
    while (n != 0 && items[n - 1] == NULL) {
        n--;
        count = n;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BA020", func_800F1E1C);
#endif

#ifdef NON_MATCHING
void Unk_800F1F80::func_800F1EA0() {  // differs: matches; needs _._12Unk_800F1B78
    for (u32 i = 0; i < count; i++) {
        if (items[i] != NULL) {
            items[i]->func_800F0D10();
            delete items[i];
        }
    }
    if (capacity != 0 && items != NULL) {
        delete[] items;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BA020", func_800F1EA0);
#endif

void Unk_800F1F80::func_800F1F4C() {
}

#ifdef NON_MATCHING
Unk_800F1F80::~Unk_800F1F80() {  // differs: matches; needs its atlas name (_._12Unk_800F1F80)
    D_801286D0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_BA020", func_800F1F54);
#endif

Unk_800F1F80::Unk_800F1F80() {
    count = 0;
    capacity = 0;
    items = NULL;
    D_801286D0 = this;
}
