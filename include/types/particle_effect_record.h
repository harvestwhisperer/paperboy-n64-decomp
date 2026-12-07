#ifndef PARTICLE_EFFECT_RECORD_H
#define PARTICLE_EFFECT_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

// particle_effect_record: a record of type 0x30000 (effect ParticleEffect): `unk6C` names a resource that
// loads into list 2 of gEffectResources (EffectDatabase::loadParticle).
struct ParticleEffectRecord : EffectRecord {
    /* 0x20 */ char unk20[8];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ EffectRecordVec3 unk48;
    /* 0x54 */ EffectRecordVec3 unk54;
    /* 0x60 */ EffectRecordVec3 unk60;
    /* 0x6C */ char unk6C[8];
    /* 0x74 */ EffectRecordVec3 unk74;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ f32 unk84;
    /* 0x88 */ f32 unk88;

    ParticleEffectRecord();
    ~ParticleEffectRecord();
};
SIZE_ASSERT(ParticleEffectRecord, 0x8C);

#endif
