#ifndef CAMERA_GOL_TRANSFORM_H
#define CAMERA_GOL_TRANSFORM_H

#include "common.h"
#include "types/gol_transform_base.h"
#include "types/vector.h"

class GolTransform : public GolTransformBase {
  public:
    /* 0x10 */ Mat4f local;  // relative to the parent; row 3 is the translation
    /* 0x50 */ Mat4f world;  // local x parent's world (updateFromParent)

    void updateWorld();
    void transformPoint(f32* src, f32* dst);
    void inverseTransformPoint(f32* src, f32* dst);
    void transformVector(f32* src, f32* dst);
    void inverseTransformVector(f32* src, f32* dst);
    void getRotation(f32* quat);
    void getAxes(f32* a, f32* b, f32* c);
    void getForwardUp(f32* a, f32* b);
    void getRightForward(f32* a, f32* b);
    void setForwardUp(f32* a, f32* b);
    void setRightForward(f32* a, f32* b);
    void setRotation(f32* quat);
    void getRight(f32* vec);
    void getUp(f32* vec);
    void getForward(f32* vec);
    f32 distanceSqTo(f32* vec);
    void getPosition(f32* vec);
    void setPosition(f32* vec);
    void copyFrom(GolTransformBase* src);

    void updateWorldScaled(f32 scale);
    void updateFromParent(GolTransform* parent);
    GolTransform();
    void getWorldPosition(f32* vec);
    f32* getWorldMatrix();
    f32* getLocalMatrix();
};

SIZE_ASSERT(GolTransform, 0x90);

#endif
