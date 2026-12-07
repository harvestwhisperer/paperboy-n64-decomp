#ifndef EFFECT_H
#define EFFECT_H

// The vtable stays asm (INCLUDE_RODATA in tu_E1460) until its rename: this keeps the compiler
// from emitting it, and every body is an ordinary definition in ROM order.
#pragma interface

#include "common.h"
#include "types/visual.h"

struct EffectRecord;
class GameObject;
struct Unk_800CAA20;

// tu_E1460: the base of the seven effect classes built from Master.EDB records
// (EffectMaster::create, one class per record type 0x10000..0x70000). Effects of one
// owner form a list through `next`; slots 3/4 pass on down the list. `active` (the base's
// unk0) and `unk1C` drive the start/stop calls to the master (onResourceReleased/requestResource).
class Effect : public Visual {
  public:
    /* 0x08 */ Effect* next;
    /* 0x0C */ GameObject* owner;
    /* 0x10 */ EffectRecord* record;      // the Master.EDB record it was made from
    /* 0x14 */ s32 type;                  // the record's type word
    /* 0x18 */ s8 priority;               // orders the slots of a EffectResourceList list
    /* 0x1C */ s32 unk1C;

    Effect();
    void release();
    s32 update(s32 dt);
    s32 draw();
    virtual ~Effect();
    virtual void setup(s32 type, GameObject* owner, EffectRecord* record);
    virtual void enable();
    virtual void disable();
    virtual void activate();
    virtual void deactivate();
    virtual void takeResource(Unk_800CAA20* handle);
    virtual void releaseResource();

    s8 getPriority();
    s32 isRunning();
    s32 hasResource();
    s32 isActive();
    Effect* getNext();
    void setNext(Effect* next);
    EffectRecord* getRecord();
};
SIZE_ASSERT(Effect, 0x20);

#endif
