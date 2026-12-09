#ifndef SRC_SEG2_PLAYER_H
#define SRC_SEG2_PLAYER_H

#include "common.h"
#include "types/game.h"
#include "types/player.h"

struct Route;
class GameObjectManager;
class ObjectDescDb;
struct GolAnimatedEntity;

#ifdef __cplusplus
extern "C" {
#endif
extern Player* gPlayer;
extern ObjectDescDb* gObjectDescDb;
extern GameObjectManager* gGameObjectManager;
extern Route* gRoute;
extern Trick gTricks[];
extern s32 gTrickCount;
extern s32 gRidingSoundDelay;
void Model_SwitchAnim(GolAnimatedEntity* model, s32 anim, s32 blend);
void TrickCounter_startJump(TrickCounter* t) asm("startJump__12TrickCounter");
TrickCounter* TrickCounter_construct(TrickCounter* t) asm("__12TrickCounter");
// Ground points around the player that event 18 levels it on (left, right, front, back).
extern Vec3f D_80128FDC;
extern Vec3f D_80128FE8;
extern Vec3f D_80128FF4;
extern Vec3f D_80129000;
#ifdef __cplusplus
}
#endif

#endif
