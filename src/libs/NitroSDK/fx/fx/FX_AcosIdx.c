#include <nitro/types.h>

#pragma thumb on

extern s16 FX_SinCosTable_[][2];

u16 FX_AcosIdx(fx32 x) {
    s32 lo, hi, mid;
    s16 v;
    if (x >= 0) {
        lo = 0;
        hi = 1024;
    } else {
        lo = 1024;
        hi = 2048;
    }
    v = (s16)x;
    while (lo <= hi) {
        s16 t;
        mid = (lo + hi) / 2;
        t = FX_SinCosTable_[mid][1];
        if (v == t) {
            break;
        }
        if (t < v) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return (u16)(((s32)(mid * 2 + 1) << 16) / 8192);
}

#pragma thumb reset
