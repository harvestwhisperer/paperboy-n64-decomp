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
extern Trick gTricks[137];
extern s32 gTrickCount;
extern s32 gRidingSoundDelay;
void Model_SwitchAnim(GolAnimatedEntity* model, s32 anim, s32 blend);
void TrickCounter_startJump(TrickCounter* t) CXX_LABEL("startJump__12TrickCounter", "_ZN12TrickCounter9startJumpEv");
// Ground points around the player that event 18 levels it on (left, right, front, back).
extern Vec3f gPlayerRightPoint;
extern Vec3f gPlayerLeftPoint;
extern Vec3f gPlayerFrontPoint;
extern Vec3f gPlayerBackPoint;
#ifdef __cplusplus
}
#endif

#endif
