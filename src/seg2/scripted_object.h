#ifndef SRC_SEG2_SCRIPTED_OBJECT_H
#define SRC_SEG2_SCRIPTED_OBJECT_H

#include "common.h"
#include "types/vector.h"

class GameObject;
class Player;
class ParticleEffect;

#ifdef __cplusplus
extern "C" {
#endif
// The script's direction tests (interpret).
s32 Script_GetQuadrant(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
void Script_InterceptDir(Vec3f pos, Vec3f vel, Vec3f center, f32 radius, Vec3f* out);
s32 Script_IsOnSide(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
s32 Script_IsAhead(Vec3f dir, Vec3f up, Vec3f from, Vec3f to);
extern char sAddTimeText[]; // interpret: the seconds added, as text
extern Vec3f sScriptPoint;        // the point the point/sphere getters return
#ifdef __cplusplus
}
#endif

#endif
