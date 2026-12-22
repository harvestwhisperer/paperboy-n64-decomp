#ifndef EFFECT_RECORD_H
#define EFFECT_RECORD_H

#include "common.h"

class TrackObj;
struct N64MaterialSet;
class N64TextureSet;

// EffectRecord::type: the class of the effect (EffectMaster::create).
#define EFFECT_CLASS 0xFFFF0000
#define EFFECT_TYPE1 0x10000
#define EFFECT_TYPE2 0x20000
#define EFFECT_PARTICLE 0x30000
#define EFFECT_TYPE4 0x40000
#define EFFECT_MODEL 0x50000
#define EFFECT_PALETTE_CYCLE 0x60000
#define EFFECT_TRAIL 0x70000

struct EffectRecord {
    /* 0x00 */ s32 mode;
    /* 0x04 */ s32 used;
    /* 0x08 */ TrackObj* handle;
    /* 0x0C */ N64MaterialSet* materials;
    /* 0x10 */ N64TextureSet* textures;
    /* 0x14 */ char name[8];
    /* 0x1C */ s32 type;

    EffectRecord();
    ~EffectRecord();
};

#endif
