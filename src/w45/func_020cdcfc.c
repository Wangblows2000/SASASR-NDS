#include <nitro/types.h>
#include "w45/hw.h"

typedef struct {
    fx32 x, y, z;
} UnkVec_020cdcfc;

fx32 func_020cdcfc(const UnkVec_020cdcfc *a, const UnkVec_020cdcfc *b) {
    s64 sq;
    fx32 d;
    d = a->x - b->x;
    sq = (s64)d * d;
    d = a->y - b->y;
    sq += (s64)d * d;
    d = a->z - b->z;
    sq += (s64)d * d;
    sq <<= 2;
    W45_SQRTCNT = 1;
    *(volatile u64 *)0x040002b8 = sq;
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)(((s32)W45_SQRT_RES + 1) >> 1);
}
