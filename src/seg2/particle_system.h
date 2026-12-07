#ifndef SRC_SEG2_PARTICLE_SYSTEM_H
#define SRC_SEG2_PARTICLE_SYSTEM_H

#include "common.h"

extern "C" {
void ParticleSystem_SetHeapId(s32);
class N64Platform;
struct Vec3f;
class GolTexture;
struct EffectRecordVec3;
}

// The heap id the particle arrays come from (-1: the default).
extern s32 gParticleSystemHeapId;

#endif
