#ifndef EFFECT_RESOURCES_H
#define EFFECT_RESOURCES_H

#pragma interface

#include "common.h"
#include "types/effect_resource_list.h"

// effect_resources: the effects' six resource lists, the one instance gEffectResources (made by
// EffectMaster::init__12EffectMaster). Records of type 0x50000 load into list 1, 0x30000 into list 2,
// 0x60000 into list 5 (EffectDatabase).
class EffectResources {
  public:
    /* 0x00 */ EffectResourceList lists[6];

    EffectResources();
    ~EffectResources();

    void update(void* arg);
    void beginLoad();
    void clear();
    void initKinds();
};
SIZE_ASSERT(EffectResources, 0x78);

#endif
