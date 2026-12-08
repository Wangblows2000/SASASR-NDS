#include <nitro/types.h>
#include "w45/hw.h"
typedef struct { fx32 x, y, z; } V;
fx32 func_020cdb88(const V *v) {
    s64 sq;
    sq = (s64)v->x * v->x;
    sq += (s64)v->y * v->y;
    sq += (s64)v->z * v->z;
    sq <<= 2;
    W45_SQRTCNT = 1;
    *(volatile u64 *)0x040002b8 = sq;
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)(((s32)W45_SQRT_RES + 1) >> 1);
}
