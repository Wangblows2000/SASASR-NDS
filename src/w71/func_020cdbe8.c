#include <nitro/types.h>
#include "w45/hw.h"

typedef struct UnkVec_020cdbe8 {
    fx32 x, y, z;
} UnkVec_020cdbe8;

void func_020cdbe8(const UnkVec_020cdbe8 *src, UnkVec_020cdbe8 *dst) {
    s64 sq;
    s32 root;
    s64 inv;

    sq = (s64)src->x * src->x;
    sq += (s64)src->y * src->y;
    sq += (s64)src->z * src->z;
    W45_DIVCNT = 2;
    *(s64 *)0x04000290 = (s64)1 << 56;
    *(s64 *)0x04000298 = sq;
    W45_SQRTCNT = 1;
    *(s64 *)0x040002b8 = sq << 2;
    while (W45_SQRTCNT & W45_BUSY) {
    }
    root = (s32)W45_SQRT_RES;
    while (W45_DIVCNT & W45_BUSY) {
    }
    inv = W45_DIV_RES64 * root;
    dst->x = (fx32)((inv * src->x + ((s64)1 << 44)) >> 45);
    dst->y = (fx32)((inv * src->y + ((s64)1 << 44)) >> 45);
    dst->z = (fx32)((inv * src->z + ((s64)1 << 44)) >> 45);
}
