#ifndef EFFECT_RECORD_H
#define EFFECT_RECORD_H

#include "common.h"

class TrackObj;
struct N64MaterialSet;
class N64TextureSet;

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
