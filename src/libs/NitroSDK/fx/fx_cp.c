#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

fx32 FX_Div(fx32 numer, fx32 denom) {
    FX_DivAsync(numer, denom);
    return FX_GetDivResult();
}

fx32 FX_Inv(fx32 x) {
    FX_InvAsync(x);
    return FX_GetDivResult();
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */
#define W45_DIVCNT     (*(volatile u16 *)DSREG(0x04000280))
#define W45_DIV_RES64  (*(s64 *)DSREG(0x040002a0))
#define W45_SQRTCNT    (*(volatile u16 *)DSREG(0x040002b0))
#define W45_SQRT_RES   (*(u32 *)DSREG(0x040002b4))
#define W45_BUSY       0x8000

#pragma thumb on

s64 FX_InvFx64c(fx32 x) {
    FX_InvAsync(x);
    while (W45_DIVCNT & W45_BUSY) {
    }
    return W45_DIV_RES64;
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

fx32 FX_Sqrt(fx32 x) {
    if (x > 0) {
        W45_SQRTCNT = 1;
        *(volatile u64 *)DSREG(0x040002b8) = (u64)x << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

fx32 FX_InvSqrt(fx32 x) {
    if (x > 0) {
        s64 inv;
        u32 s;
        FX_InvAsync(x);
        FX_SqrtAsync(x);
        inv = FX_GetDivResultFx64c();
        while (W45_SQRTCNT & W45_BUSY) {
        }
        s = W45_SQRT_RES;
        return (fx32)((s64)((u64)inv * s + 0x20000000000ULL) >> 42);
    }
    return 0;
}

u64 FX_GetDivResultFx64c(void) {
    while (*(volatile u16 *)DSREG(0x04000280) & 0x8000) {
    }
    return *(u64 *)DSREG(0x040002a0);
}
#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

fx32 FX_GetDivResult(void) {
    while (W45_DIVCNT & W45_BUSY) {
    }
    return (fx32)((W45_DIV_RES64 + 0x80000) >> 20);
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

void FX_InvAsync(fx32 x) {
    W45_DIVCNT = 1;
    *(volatile u64 *)DSREG(0x04000290) = (u64)1 << 44;
    *(volatile u64 *)DSREG(0x04000298) = (u32)x;
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

void FX_SqrtAsync(fx32 x) {
    if (x > 0) {
        W45_SQRTCNT = 1;
        *(volatile u64 *)DSREG(0x040002b8) = (u64)x << 32;
    } else {
        W45_SQRTCNT = 1;
        *(volatile u64 *)DSREG(0x040002b8) = 0;
    }
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

fx32 FX_GetSqrtResult(void) {
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)((W45_SQRT_RES + 0x200) >> 10);
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

void FX_DivAsync(fx32 numer, fx32 denom) {
    W45_DIVCNT = 1;
    *(volatile u64 *)DSREG(0x04000290) = ((u64)numer << 32);
    *(volatile u64 *)DSREG(0x04000298) = (s64)(u32)denom;
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

s32 FX_DivS32(s32 numer, s32 denom) {
    W45_DIVCNT = 0;
    *(volatile u32 *)DSREG(0x04000290) = numer;
    *(volatile u64 *)DSREG(0x04000298) = (u32)denom;
    while (W45_DIVCNT & W45_BUSY) {
    }
    return *(s32 *)DSREG(0x040002a0);
}

#pragma thumb reset

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

#pragma thumb on

s32 FX_ModS32(s32 numer, s32 denom) {
    W45_DIVCNT = 0;
    *(volatile u32 *)DSREG(0x04000290) = numer;
    *(volatile u64 *)DSREG(0x04000298) = (u32)denom;
    while (W45_DIVCNT & W45_BUSY) {
    }
    return *(s32 *)DSREG(0x040002a8);
}

#pragma thumb reset

