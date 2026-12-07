#ifndef EFFECT_RESOURCE_LIST_H
#define EFFECT_RESOURCE_LIST_H

#pragma interface

#include "common.h"

class Effect;
struct Unk_800CAA20;

// One slot of a EffectResourceList list: a named resource handle and the effect using it.
struct EffectResourceList_Entry {
    /* 0x00 */ Effect* effect;
    /* 0x04 */ Unk_800CAA20* handle;
    /* 0x08 */ char name[8];
};
SIZE_ASSERT(EffectResourceList_Entry, 0x10);

// effect_resource_list: a list of resource slots shared by the effects (six of them in EffectResources). The
// first `active` entries are in use, ordered by their effects' priority; claimSlot hands a
// slot to an effect (stopping the effect that held it).
class EffectResourceList {
  public:
    /* 0x00 */ s32 kind; // the list's index in EffectResources; 7 when cleared
    /* 0x04 */ EffectResourceList_Entry* entries;
    /* 0x08 */ u32 count;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ u32 active;

    EffectResourceList();
    ~EffectResourceList();

    EffectResourceList_Entry* claimSlot(Effect* effect, u32 index);
    void removeHandle(Unk_800CAA20* handle);
    Unk_800CAA20* claimByName(const char* name, Effect* effect);
    Unk_800CAA20* claimAny(Effect* effect);
    s32 canClaim(s8 priority);
    void addNamed(const char* name, Unk_800CAA20* handle);
    void add(Unk_800CAA20* handle);
    void update(void* arg);
    void clear();
    void setKind(s32 kind);
};
SIZE_ASSERT(EffectResourceList, 0x14);

#endif
