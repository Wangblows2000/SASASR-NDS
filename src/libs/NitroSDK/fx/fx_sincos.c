#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/fx/fx_cp.h"

u64 FXi_SinOctant(u64 x) {
    u32 x2;
    u64 t;

    if (x == (1ULL << 32)) {
        return 0xb504f334ULL;
    }
    x2 = (u32)((x * x) >> 32);
    t = (1ULL << 32) - ((x2 * 0x02317888ULL) >> 32);
    t = (1ULL << 32) - ((t * ((x2 * 0x03c2857cULL) >> 32)) >> 32);
    t = (1ULL << 32) - ((t * ((x2 * 0x07e54b84ULL) >> 32)) >> 32);
    t = 0xc90fdaa2ULL - ((t * ((x2 * 0x14abbce6ULL) >> 32)) >> 32);
    return (t * x) >> 32;
}

u64 FXi_CosOctant(u64 x) {
    u32 t;
    u64 r;
    if (x == 0x100000000ULL) {
        return 0xb504f334ULL;
    }
    t = (u32)((x * x) >> 32);
    r = 0x100000000ULL - (((u64)t * 0x02d1e41dULL) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x054387adULL) >> 32)) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x0d28d331ULL) >> 32)) >> 32);
    r = 0x100000000ULL - ((r * (((u64)t * 0x4ef4f327ULL) >> 32)) >> 32);
    return r;
}

#pragma thumb on

s64 FX_SinFx64c(fx32 x) {
    s64 q;
    s32 n;
    s64 r;
    if (x < 0) {
        return -FX_SinFx64c(-x);
    }
    q = (s64)((u64)(s64)x * 0x145F306DDULL) >> 12;
    n = (s32)(q >> 32);
    q &= 0xFFFFFFFFLL;
    if (n & 1) {
        q = 0x100000000LL - q;
    }
    if ((n + 1) & 2) {
        r = FXi_CosOctant(q);
    } else {
        r = FXi_SinOctant(q);
    }
    if ((n & 7) > 3) {
        r = -r;
    }
    return r;
}

s64 FX_CosFx64c(fx32 x) {
    s64 q;
    s32 n;
    s64 r;
    if (x < 0) {
        return FX_CosFx64c(-x);
    }
    q = (s64)((u64)(s64)x * 0x145F306DDULL) >> 12;
    n = (s32)(q >> 32);
    q &= 0xFFFFFFFFLL;
    if (n & 1) {
        q = 0x100000000LL - q;
    }
    if ((n + 1) & 2) {
        r = FXi_SinOctant(q);
    } else {
        r = FXi_CosOctant(q);
    }
    if (((n + 2) & 7) > 3) {
        r = -r;
    }
    return r;
}

#pragma thumb reset

