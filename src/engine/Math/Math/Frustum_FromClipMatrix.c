#include <nitro/types.h>

#pragma thumb on

void Plane_Normalize(fx32 *q);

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
