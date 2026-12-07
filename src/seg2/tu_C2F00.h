#ifndef SRC_SEG2_TU_C2F00_H
#define SRC_SEG2_TU_C2F00_H

#include "common.h"
#include "types/vector.h"

struct Unk_800F252C;
class Unk_800B8BC8;
class Unk_80128FD8;
class Unk_800BC8F8;

#ifdef __cplusplus
extern "C" {
#endif
// The script's direction tests (func_800FBA94).
s32 func_800FAB20(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
void func_800FAC64(Vec3f pos, Vec3f vel, Vec3f center, f32 radius, Vec3f* out);
s32 func_80101C90(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
s32 func_80101D58(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
extern const char D_800B8FA0[]; // "%d", shared with func_800FBA94
extern const char D_800B92EC[]; // "CHECKPOINT"
extern Vec3f D_80129610;        // the point the point/sphere getters return
#ifdef __cplusplus
}
#endif

#endif
