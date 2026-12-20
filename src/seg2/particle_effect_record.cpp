#include "common.h"
#include "types/particle_effect_record.h"

ParticleEffectRecord::ParticleEffectRecord() {
    emitPeriod = 30;
    count = 1;
    width = 0;
    widthGrowth = 0;
    height = 0;
    heightGrowth = 0;
    radius = 0;
    unk3C = 0;
    steer = 0;
    steerMaxSpeed = 0;
    steerStrength = 0;
    accel.clear();
    velocity.clear();
    spread.clear();
    offset.clear();
    resource[0] = '\0';
    type = EFFECT_PARTICLE;
}

ParticleEffectRecord::~ParticleEffectRecord() {
}
