#include <nitro/types.h>
#include "engine/Math/Math.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on
BOOL QuadBounds_ContainsPoint(s32 x, s32 y, Pt_02037420 *q)
{
    s32 minx = 256, maxx = 0, miny = 192, maxy = 0;
    if (q[0].x < minx) minx = q[0].x;
    if (minx > q[1].x) minx = q[1].x;
    if (minx > q[2].x) minx = q[2].x;
    if (minx > q[3].x) minx = q[3].x;
    if (q[0].x > maxx) maxx = q[0].x;
    if (maxx < q[1].x) maxx = q[1].x;
    if (maxx < q[2].x) maxx = q[2].x;
    if (maxx < q[3].x) maxx = q[3].x;
    if (q[0].y < miny) miny = q[0].y;
    if (miny > q[1].y) miny = q[1].y;
    if (miny > q[2].y) miny = q[2].y;
    if (miny > q[3].y) miny = q[3].y;
    if (q[0].y > maxy) maxy = q[0].y;
    if (maxy < q[1].y) maxy = q[1].y;
    if (maxy < q[2].y) maxy = q[2].y;
    if (maxy < q[3].y) maxy = q[3].y;
    if (x > minx && x < maxx && y > miny && y < maxy) {
        return TRUE;
    }
    return FALSE;
}

void Frustum_FromClipMatrix(fx32 *out, const fx32 *m, u8 normalize) {
    s32 i;
    out[0] = m[2];
    out[1] = m[6];
    out[2] = m[10];
    out[3] = m[14];
    out[4] = m[3] + m[0];
    out[5] = m[7] + m[4];
    out[6] = m[11] + m[8];
    out[7] = m[15] + m[12];
    out[8] = m[3] - m[0];
    out[9] = m[7] - m[4];
    out[10] = m[11] - m[8];
    out[11] = m[15] - m[12];
    out[12] = m[3] - m[1];
    out[13] = m[7] - m[5];
    out[14] = m[11] - m[9];
    out[15] = m[15] - m[13];
    out[16] = m[3] + m[1];
    out[17] = m[7] + m[5];
    out[18] = m[11] + m[9];
    out[19] = m[15] + m[13];
    if (normalize == TRUE) {
        for (i = 4; i >= 0; i--) {
            Plane_Normalize(out + i * 4);
        }
    }
}

#pragma thumb reset

