#ifndef EFFECT_MASTER_H
#define EFFECT_MASTER_H

// effect_master emits the inline members (#pragma implementation).
#pragma interface

#include "common.h"

class Effect;
class GameObject;
class EffectResources;
struct EffectDatabase;

// effect_master: the effect master, the one instance D_80129570. Loads Master.EDB (directory "OBF")
// into its record database (`records`), keeps the six resource lists (`lists`), makes an effect
// from a record by name (create) and destroys it (destroy).
class EffectMaster {
  public:
    /* 0x00 */ EffectResources* lists;
    /* 0x04 */ EffectDatabase* records;

    EffectMaster();
    ~EffectMaster();

    Effect* create(const char* name, GameObject* owner);
    void onResourceReleased(Effect* effect);
    void requestResource(Effect* effect);
    void destroy(Effect* effect);
    Effect* newTrailEffect();
    Effect* newModelEffect();
    Effect* newEffectType4();
    Effect* newParticleEffect();
    Effect* newPaletteCycleEffect();
    Effect* newEffectType2();
    Effect* newEffectType1();
    void update(void* arg);
    void shutdown();
    void loadResources();
    void init();
};
SIZE_ASSERT(EffectMaster, 0x8);

#endif
