#ifndef SRC_SEG2_COLLISION_GRID_H
#define SRC_SEG2_COLLISION_GRID_H

#include "common.h"
#include "types/vector.h"

class GameObject;
class ScriptedObject;
struct Route;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 sSeparateDepth; // nesting of Collision_Separate
void Collision_PushApart(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag);
void Collision_Separate(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag);
void Collision_SeparateSpheres(GameObject* a, GameObject* b, f32 t);
f32 Collision_DistanceToSphere(Vec3f* pos, GameObject* obj);
#ifdef __cplusplus
}
#endif

#endif
