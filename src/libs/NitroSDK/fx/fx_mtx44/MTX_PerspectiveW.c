#include <nitro/types.h>

typedef struct {
    fx32 m[16];
} Mtx44_020cd588;

fx32 FX_Div(fx32 numer, fx32 denom);
s64 FX_GetDivResultFx64c(void);
fx32 FX_GetDivResult(void);

static inline void DivStart_020cd588(fx32 numer, fx32 denom)
{
    *(u64 *)0x04000290 = (u64)numer << 32;
    *(u64 *)0x04000298 = (u32)denom;
}

void MTX_PerspectiveW(fx32 fovySin, fx32 fovyCos, fx32 aspect, fx32 n, fx32 f, fx32 scaleW, Mtx44_020cd588 *mtx)
{
    fx32 cot;
    s64 t;

    cot = FX_Div(fovyCos, fovySin);
    DivStart_020cd588(0x1000, n - f);
    if (scaleW != 0x1000) {
        cot = cot * scaleW / 0x1000;
    }
    mtx->m[1] = 0;
    mtx->m[2] = 0;
    mtx->m[3] = 0;
    mtx->m[4] = 0;
    mtx->m[5] = cot;
    mtx->m[6] = 0;
    mtx->m[7] = 0;
    mtx->m[8] = 0;
    mtx->m[9] = 0;
    mtx->m[11] = -scaleW;
    mtx->m[12] = 0;
    mtx->m[13] = 0;
    mtx->m[15] = 0;
    t = FX_GetDivResultFx64c();
    DivStart_020cd588(cot, aspect);
    if (scaleW != 0x1000) {
        t = t * scaleW / 0x1000;
    }
    mtx->m[10] = (fx32)((t * (f + n) + 0x80000000LL) >> 32);
    mtx->m[14] = (fx32)((t * (fx32)(((s64)(n << 1) * f + 0x800) >> 12) + 0x80000000LL) >> 32);
    mtx->m[0] = FX_GetDivResult();
}
