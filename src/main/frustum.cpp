#include "common.h"
#include "src/main/frustum.h"

// Classifies a box (min xyz, max xyz) against the six frustum planes: 0 outside, 1 crossing,
// 2 inside.
s32 Frustum_TestBox(FrustumData* frustum, f32* box) {
    f32(*plane)[4] = frustum->planes;
    f32(*end)[4] = frustum->planes + 6;
    s32 bits = 0;

    if (plane < end) {
        f32 x0 = box[0];
        f32 y0 = box[1];
        f32 z0 = box[2];
        f32 x1 = box[3];
        f32 y1 = box[4];
        f32 z1 = box[5];

        do {
            f32 A = (*plane)[0];
            f32 B = (*plane)[1];
            f32 C = (*plane)[2];
            f32 D = (*plane)[3];

            f32 Ax0 = A * x0;
            f32 By0 = B * y0;
            f32 Cz0 = C * z0 + D;
            f32 Ax1 = A * x1;
            f32 By1 = B * y1;
            f32 Cz1 = C * z1 + D;

            s32 count = 0;

            f32 sum = By0 + Cz0;
            if (sum + Ax0 < 0.0f) {
                bits |= 0x01;
                count++;
            }
            if (sum + Ax1 < 0.0f) {
                bits |= 0x02;
                count++;
            }

            sum = Ax0 + By1;
            if (sum + Cz0 < 0.0f) {
                bits |= 0x04;
                count++;
            }
            if (sum + Cz1 < 0.0f) {
                bits |= 0x20;
                count++;
            }

            sum = By0 + Cz1;
            if (Ax0 + sum < 0.0f) {
                bits |= 0x08;
                count++;
            }
            if (Ax1 + sum < 0.0f) {
                bits |= 0x40;
                count++;
            }

            sum = Ax1 + By1;
            if (Cz1 + sum < 0.0f) {
                bits |= 0x10;
                count++;
            }
            if (Cz0 + sum < 0.0f) {
                bits |= 0x80;
                count++;
            }

            if (count == 8) {
                return FRUSTUM_OUTSIDE;
            }
            plane++;
        } while (plane < end);
    }

    if (bits == 0) {
        return FRUSTUM_INSIDE;
    }
    return FRUSTUM_CROSSING;
}

// Classifies a sphere against the six frustum planes: 0 outside, 1 crossing, 2 inside.
s32 Frustum_TestSphere(FrustumData* frustum, Vec3f* point, f32 radius) {
    s32 inside = 0;
    f32(*plane)[4] = frustum->planes;
    f32(*end)[4] = frustum->planes + 6;

    while (plane < end) {
        f32 dot = (*plane)[0] * point->x + (*plane)[1] * point->y + (*plane)[2] * point->z + (*plane)[3];

        if (radius < dot) {
            inside++;
        } else if (dot < -radius) {
            return FRUSTUM_OUTSIDE;
        }

        plane++;
    }

    if (inside == 6) {
        return FRUSTUM_INSIDE;
    }
    return FRUSTUM_CROSSING;
}
