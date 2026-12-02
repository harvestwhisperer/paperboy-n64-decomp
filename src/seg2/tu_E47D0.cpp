#include "common.h"
#include "types/unk_8011C9A4.h"
#include "types/unk_800BC6D0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_E1810.h"
#include "src/seg2/tu_90C10.h"

#ifdef NON_MATCHING
// differs: the D_80129570 load is scheduled before the slot address
Unk_8011C9A4_Entry* Unk_8011C9A4::func_8011C3F0(Unk_800BC6D0* effect, u32 index) {
    u32 i;
    s32 priority;

    if (active != 0 && index < active) {
        D_80129570->func_801195D8(entries[index].effect);
    }
    {
        Unk_8011C9A4_Entry tmp = entries[index];
        entries[index] = entries[active];
        entries[active] = tmp;
    }
    entries[active].effect = effect;

    i = active;
    priority = effect->priority;
    for (; i != 0; i--) {
        Unk_8011C9A4_Entry tmp;
        if (priority >= entries[i - 1].effect->priority) {
            break;
        }
        tmp = entries[i - 1];
        entries[i - 1] = entries[i];
        entries[i] = tmp;
    }
    active++;
    return &entries[active - 1];
}
#else
INCLUDE_ASM("src/seg2/tu_E47D0", func_8011C3F0);
#endif

void Unk_8011C9A4::func_8011C5BC(Unk_800CAA20* handle) {
    Unk_8011C9A4_Entry* entry = entries;
    u32 i;

    for (i = 0; i < count; entry++, i++) {
        if (entry->handle == handle) {
            Unk_8011C9A4_Entry tmp = *entry;
            memcpy(entry, entry + 1, (count - i - 1) * sizeof(Unk_8011C9A4_Entry));
            entries[count - 1] = tmp;
            active--;
            entries[count - 1].effect = NULL;
            D_801272D0->func_800CA9D4((Unk_800C87D8*)handle, NULL, 0, 0);
            return;
        }
    }
}

Unk_800CAA20* Unk_8011C9A4::func_8011C6CC(const char* name, Unk_800BC6D0* effect) {
    u32 i = 0;
    Unk_8011C9A4_Entry* entry = NULL;

    if (count != 0) {
        do {
            if (func_8000D374(entries[i].name, name) == 0) {
                entry = func_8011C3F0(effect, i);
                break;
            }
            i++;
        } while (i < count);
    }
    return entry->handle;
}

#ifdef NON_MATCHING
// differs: the branch: count - 1 sits in the delay slot of a bnez
Unk_800CAA20* Unk_8011C9A4::func_8011C770(Unk_800BC6D0* effect) {
    u32 index = 0;

    if (active < count) {
        index = count - 1;
    }
    return func_8011C3F0(effect, index)->handle;
}
#else
INCLUDE_ASM("src/seg2/tu_E47D0", func_8011C770);
#endif

s32 Unk_8011C9A4::func_8011C7A8(s8 priority) {
    if (active < count) {
        return TRUE;
    }
    if (count == 0) {
        return FALSE;
    }
    return priority >= entries[0].effect->priority;
}

void Unk_8011C9A4::func_8011C7F4(const char* name, Unk_800CAA20* handle) {
    if (count == capacity) {
        Unk_8011C9A4_Entry* old = entries;
        entries = new Unk_8011C9A4_Entry[count + 20];
        if (old != NULL) {
            memcpy(entries, old, capacity * sizeof(Unk_8011C9A4_Entry));
            delete[] old;
            memset(&entries[capacity], 0, 20 * sizeof(Unk_8011C9A4_Entry));
        }
        capacity += 20;
    }
    entries[count].handle = handle;
    func_8000D2FC(entries[count].name, name);
    count++;
}

void Unk_8011C9A4::func_8011C8D8(Unk_800CAA20* handle) {
    char name[8] = "";
    func_8011C7F4(name, handle);
}

void Unk_8011C9A4::func_8011C930(void* arg) {
}

void Unk_8011C9A4::func_8011C938() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
    kind = 7;
}

void Unk_8011C9A4::func_8011C978(s32 kind) {
    this->kind = kind;
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C9A4)
Unk_8011C9A4::~Unk_8011C9A4() {
}
#else
INCLUDE_ASM("src/seg2/tu_E47D0", func_8011C980);
#endif

Unk_8011C9A4::Unk_8011C9A4() {
    kind = 7;
    entries = NULL;
    count = 0;
    capacity = 0;
    active = 0;
}

// The linker filled the rest of the word after the TU's one literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x80, 0x00, 0x00");
#else
RODATA_JUNK("0x00, 0x00, 0x00");
#endif
