#ifndef UNK_800CAA20_H
#define UNK_800CAA20_H

#include "common.h"

class N64Platform;
class GolTextureSet;
struct GolModelEntity;

// What track_obj_manager's makeTrackObj makes from a loaded resource (S3's TU; only the fields the
// effects use are known): a model instance. The Master.EDB effects keep these in their
// resource lists and hold the current one in Visual::unk0.
struct Unk_800CAA20 {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ GolTextureSet* textures;
    /* 0x0C */ u8 padC[0x8];
    /* 0x14 */ GolModelEntity* model;
    /* 0x18 */ u8 pad18[0x24];
    /* 0x3C */ N64Platform** unk3C;
};

#endif
