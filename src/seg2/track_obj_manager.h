#ifndef SRC_SEG2_TRACK_OBJ_MANAGER_H
#define SRC_SEG2_TRACK_OBJ_MANAGER_H

#include "common.h"

#include "types/track_obj_manager.h"

extern "C" {
extern TrackObjManager* gTrackObjManager;
extern s32 D_801272B0;
extern s32 D_801272B4;
extern s32 gDrawObjects; // drawWorld draws the round's objects
extern s32 gDrawCollisionWorld; // drawWorld draws the collision world object
}

#endif
