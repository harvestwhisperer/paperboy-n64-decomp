#ifndef PARTICLE_EFFECT_RECORD_H
#define PARTICLE_EFFECT_RECORD_H

#include "common.h"
#include "types/effect_type4_record.h"

// particle_effect_record: a record of type 0x30000 (effect ParticleEffect): `resource` names a resource that
// loads into list 2 of gEffectResources (EffectDatabase::loadParticle).
struct ParticleEffectRecord : EffectRecord {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ f32 width;
    /* 0x2C */ f32 widthGrowth;
    /* 0x30 */ f32 height;
    /* 0x34 */ f32 heightGrowth;
    /* 0x38 */ f32 radius;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u32 emitPeriod;
    /* 0x44 */ s32 count;
    /* 0x48 */ Vec3f accel;
    /* 0x54 */ Vec3f velocity;
    /* 0x60 */ Vec3f spread;
    /* 0x6C */ char resource[8];
    /* 0x74 */ Vec3f offset;
    /* 0x80 */ s32 steer;
    /* 0x84 */ f32 steerMaxSpeed;
    /* 0x88 */ f32 steerStrength;

    ParticleEffectRecord();
    ~ParticleEffectRecord();
};
SIZE_ASSERT(ParticleEffectRecord, 0x8C);

#endif
