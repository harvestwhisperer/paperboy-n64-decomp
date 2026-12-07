#ifndef GOL_ORIENTED_ENTITY_H
#define GOL_ORIENTED_ENTITY_H

#include "common.h"
#include "types/gol_world_entity.h"
#include "types/vector.h"
#include "src/main/tu_E2C0.h"

struct GolOrientedEntity : public GolWorldEntity {
    /* 0x34 */ Mat3f rotation;
    /* 0x58 */ Vec3f translation;

    GolOrientedEntity();
    void setOrientation(Vec3f* dir, Vec3f* up);
    void worldToLocal(Vec3f* in, Vec3f* out);
    void setPosition(Vec3f* v);
    void getPosition(Vec3f* out);
    void localToWorld(Vec3f* in, Vec3f* out);
    void worldToLocalDir(Vec3f* in, Vec3f* out);
    void localToWorldDir(Vec3f* in, Vec3f* out);
    void setRotation(Mat3f* mat);
    void getRotation(Mat3f* out);
    void setOrientationYUp(Vec3f* dir, Vec3f* up);
    void setOrientationFixedUp(Vec3f* dir, Vec3f* up);
    void toLocalMatrix(Mat3f* arg1, f32 (*out)[3]);
    void mirrorY();
    void getScaledMatrix(Mat4f* out, f32 scale);
    void setHalfExtent(f32 halfExt);
    void setPos(Vec3f* v);
    void getMatrix4(Mat4f* out);
    void resetTransform();

    void copyTranslation(GolOrientedEntity* other);
    void copyRotation(GolOrientedEntity* other);
    void copyTransform(GolOrientedEntity* other);
    void writeTranslation(Mat4f* out);
    void getForward(Vec3f* out);
    void getSide(Vec3f* out);
    void getUp(Vec3f* out);
    void getRotationQuat(f32* quat);
    void getMatrix34(f32* out);
    void setRotationQuat(f32* quat);
    void getAxes(Vec3f* a, Vec3f* b);
    void getRotationRows(Vec3f* row0, Vec3f* row1, Vec3f* row2);
};

inline void GolOrientedEntity::copyTranslation(GolOrientedEntity* other) {
    translation = other->translation;
    halfExtent = -1.0f;
}

inline void GolOrientedEntity::copyRotation(GolOrientedEntity* other) {
    rotation.m[0][0] = other->rotation.m[0][0];
    rotation.m[0][1] = other->rotation.m[0][1];
    rotation.m[0][2] = other->rotation.m[0][2];
    rotation.m[1][0] = other->rotation.m[1][0];
    rotation.m[1][1] = other->rotation.m[1][1];
    rotation.m[1][2] = other->rotation.m[1][2];
    rotation.m[2][0] = other->rotation.m[2][0];
    rotation.m[2][1] = other->rotation.m[2][1];
    rotation.m[2][2] = other->rotation.m[2][2];
}

inline void GolOrientedEntity::copyTransform(GolOrientedEntity* other) {
    rotation.m[0][0] = other->rotation.m[0][0];
    rotation.m[0][1] = other->rotation.m[0][1];
    rotation.m[0][2] = other->rotation.m[0][2];
    rotation.m[1][0] = other->rotation.m[1][0];
    rotation.m[1][1] = other->rotation.m[1][1];
    rotation.m[1][2] = other->rotation.m[1][2];
    rotation.m[2][0] = other->rotation.m[2][0];
    rotation.m[2][1] = other->rotation.m[2][1];
    rotation.m[2][2] = other->rotation.m[2][2];
    translation = other->translation;
    halfExtent = -1.0f;
}

inline void GolOrientedEntity::writeTranslation(Mat4f* out) {
    out->m[3][0] = translation.x;
    out->m[3][1] = translation.y;
    out->m[3][2] = translation.z;
}

inline void GolOrientedEntity::getForward(Vec3f* out) {
    out->x = rotation.m[0][0];
    out->y = rotation.m[0][1];
    out->z = rotation.m[0][2];
}

inline void GolOrientedEntity::getSide(Vec3f* out) {
    out->x = rotation.m[1][0];
    out->y = rotation.m[1][1];
    out->z = rotation.m[1][2];
}

inline void GolOrientedEntity::getUp(Vec3f* out) {
    out->x = rotation.m[2][0];
    out->y = rotation.m[2][1];
    out->z = rotation.m[2][2];
}

inline void GolOrientedEntity::getRotationQuat(f32* quat) {
    mat3_to_quat(rotation.m, quat);
}

inline void GolOrientedEntity::getMatrix34(f32* out) {
    out[0] = rotation.m[0][0];
    out[3] = rotation.m[1][0];
    out[6] = rotation.m[2][0];
    out[1] = rotation.m[0][1];
    out[4] = rotation.m[1][1];
    out[7] = rotation.m[2][1];
    out[2] = rotation.m[0][2];
    out[5] = rotation.m[1][2];
    out[8] = rotation.m[2][2];
    out[9] = translation.x;
    out[10] = translation.y;
    out[11] = translation.z;
}

inline void GolOrientedEntity::setRotationQuat(f32* quat) {
    quat_to_mat3(quat, (f32*)&rotation);
}

inline void GolOrientedEntity::getAxes(Vec3f* a, Vec3f* b) {
    a->x = rotation.m[0][0];
    a->y = rotation.m[0][1];
    a->z = rotation.m[0][2];
    b->x = rotation.m[2][0];
    b->y = rotation.m[2][1];
    b->z = rotation.m[2][2];
}

inline void GolOrientedEntity::getRotationRows(Vec3f* row0, Vec3f* row1, Vec3f* row2) {
    row0->x = rotation.m[0][0];
    row0->y = rotation.m[0][1];
    row0->z = rotation.m[0][2];
    row1->x = rotation.m[1][0];
    row1->y = rotation.m[1][1];
    row1->z = rotation.m[1][2];
    row2->x = rotation.m[2][0];
    row2->y = rotation.m[2][1];
    row2->z = rotation.m[2][2];
}

#endif
