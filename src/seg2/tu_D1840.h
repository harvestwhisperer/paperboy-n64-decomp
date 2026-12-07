#ifndef SRC_SEG2_TU_D1840_H
#define SRC_SEG2_TU_D1840_H

#include "common.h"
#include "types/vector.h"

struct TriData;
class Unk_800EFEBC;

#ifdef __cplusplus
extern "C" {
#endif
// Puts `pos` on the ground found within 10 units above or below it; TRUE if it moved up.
s32 func_8010CE7C(Vec3f* pos, TriData* tri);
s32 func_8010CB68(Vec3f* pos, Vec3f* out, Unk_800EFEBC* probeA, Unk_800EFEBC* probeB, s32* onA);
#ifdef __cplusplus
}
#endif

#endif
