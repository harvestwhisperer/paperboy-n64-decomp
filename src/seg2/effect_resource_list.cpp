#include "common.h"
#include "types/effect_resource_list.h"
#include "types/effect.h"
#include "src/main/name_utils.h"
#include "src/seg2/effect_master.h"
#include "src/seg2/track_obj_manager.h"

#ifdef NON_MATCHING
// differs: the gEffectMaster load is scheduled before the slot address
EffectResourceList_Entry* EffectResourceList::claimSlot(Effect* effect, u32 index) {
    u32 i;
    s32 priority;

    if (active != 0 && index < active) {
        gEffectMaster->onResourceReleased(entries[index].effect);
    }
    {
        EffectResourceList_Entry tmp = entries[index];
        entries[index] = entries[active];
        entries[active] = tmp;
    }
    entries[active].effect = effect;

    i = active;
    priority = effect->priority;
    for (; i != 0; i--) {
        EffectResourceList_Entry tmp;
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
INCLUDE_ASM("src/seg2/effect_resource_list", claimSlot__18EffectResourceListP6EffectUl);
#endif

void EffectResourceList::removeHandle(Unk_800CAA20* handle) {
    EffectResourceList_Entry* entry = entries;
    u32 i;

    for (i = 0; i < count; entry++, i++) {
        if (entry->handle == handle) {
            EffectResourceList_Entry tmp = *entry;
            memcpy(entry, entry + 1, (count - i - 1) * sizeof(EffectResourceList_Entry));
            entries[count - 1] = tmp;
            active--;
            entries[count - 1].effect = NULL;
            gTrackObjManager->deleteTrackObj((TrackObj*)handle, NULL, 0, 0);
            return;
        }
    }
}

Unk_800CAA20* EffectResourceList::claimByName(const char* name, Effect* effect) {
    u32 i = 0;
    EffectResourceList_Entry* entry = NULL;

    if (count != 0) {
        do {
            if (Name8_ICompare(entries[i].name, name) == 0) {
                entry = claimSlot(effect, i);
                break;
            }
            i++;
        } while (i < count);
    }
    return entry->handle;
}

#ifdef NON_MATCHING
// differs: the branch: count - 1 sits in the delay slot of a bnez
Unk_800CAA20* EffectResourceList::claimAny(Effect* effect) {
    u32 index = 0;

    if (active < count) {
        index = count - 1;
    }
    return claimSlot(effect, index)->handle;
}
#else
INCLUDE_ASM("src/seg2/effect_resource_list", claimAny__18EffectResourceListP6Effect);
#endif

s32 EffectResourceList::canClaim(s8 priority) {
    if (active < count) {
        return TRUE;
    }
    if (count == 0) {
        return FALSE;
    }
    return priority >= entries[0].effect->priority;
}

void EffectResourceList::addNamed(const char* name, Unk_800CAA20* handle) {
    if (count == capacity) {
        EffectResourceList_Entry* old = entries;
        entries = new EffectResourceList_Entry[count + 20];
        if (old != NULL) {
            memcpy(entries, old, capacity * sizeof(EffectResourceList_Entry));
            delete[] old;
            memset(&entries[capacity], 0, 20 * sizeof(EffectResourceList_Entry));
        }
        capacity += 20;
    }
    entries[count].handle = handle;
    Name8_ToBaseName(entries[count].name, name);
    count++;
}

void EffectResourceList::add(Unk_800CAA20* handle) {
    char name[8] = "";
    addNamed(name, handle);
}

void EffectResourceList::update(void* arg) {
}

void EffectResourceList::clear() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
    kind = 7;
}

void EffectResourceList::setKind(s32 kind) {
    this->kind = kind;
}


EffectResourceList::~EffectResourceList() {
}

EffectResourceList::EffectResourceList() {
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
