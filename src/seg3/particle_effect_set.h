#ifndef SRC_SEG3_PARTICLE_EFFECT_SET_H
#define SRC_SEG3_PARTICLE_EFFECT_SET_H

#include "common.h"

extern "C" {
extern s32 gParticleEffectSetHeapId;  // heap id of the `.emb` sets' emitters and descriptions
void ParticleEffectSet_SetHeapId(s32 heap);
}

#endif
