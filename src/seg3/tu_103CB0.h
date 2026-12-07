#ifndef SRC_SEG3_TU_103CB0_H
#define SRC_SEG3_TU_103CB0_H

#include "common.h"
#include "types/vector.h"

extern "C" {
// The title screen's turning angle, kept across screens.
extern f32 gTitleSceneAngle;
// The view's forward and up directions before the scene's turn.
extern const Vec3f gTitleFlightDir;
extern const Vec3f gTitleFlightUp;
}

#endif
