#ifndef GOL_TRANSFORM_BASE_H
#define GOL_TRANSFORM_BASE_H

#include "common.h"

struct GolTransformBase {
    GolTransformBase* parent; // 0x0
    GolTransformBase* next; // 0x4
    GolTransformBase* child; // 0x8
    // vptr at 0xC
    GolTransformBase();
    void addChild(GolTransformBase* child);
    void removeChild(GolTransformBase* child);
    virtual void updateWorld() = 0;
    virtual void transformPoint(f32* src, f32* dst) = 0;
    virtual void inverseTransformPoint(f32* src, f32* dst) = 0;
    virtual void transformVector(f32* src, f32* dst) = 0;
    virtual void inverseTransformVector(f32* src, f32* dst) = 0;
    virtual void getRotation(f32* quat) = 0;
    virtual void getAxes(f32* a, f32* b, f32* c) = 0;
    virtual void getForwardUp(f32* a, f32* b) = 0;
    virtual void getRightForward(f32* a, f32* b) = 0;
    virtual void setForwardUp(f32* a, f32* b) = 0;
    virtual void setRightForward(f32* a, f32* b) = 0;
    virtual void setRotation(f32* quat) = 0;
    virtual void getRight(f32* vec) = 0;
    virtual void getUp(f32* vec) = 0;
    virtual void getForward(f32* vec) = 0;
    virtual f32 distanceSqTo(f32* vec) = 0;
    virtual void getPosition(f32* vec) = 0;
    virtual void setPosition(f32* vec) = 0;
    virtual void copyFrom(GolTransformBase* src) = 0;
};

#endif
