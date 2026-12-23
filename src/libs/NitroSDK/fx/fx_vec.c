#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_vec.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma thumb on

void VEC_Add(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)p0 + *(u32 *)p1);
    *(u32 *)((u8 *)p2 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + *(u32 *)((u8 *)p1 + 0x4));
    *(u32 *)((u8 *)p2 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + *(u32 *)((u8 *)p1 + 0x8));
}

#pragma thumb reset

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b) {
    return (fx32)(((s64)a->x * b->x + (s64)a->y * b->y + (s64)a->z * b->z + 0x800) >> 12);
}

void VEC_CrossProduct(const VecFx32 *a, const VecFx32 *b, VecFx32 *out) {
    fx32 x = (fx32)(((s64)a->y * b->z - (s64)a->z * b->y + 0x800) >> 12);
    fx32 y = (fx32)(((s64)a->z * b->x - (s64)a->x * b->z + 0x800) >> 12);
    fx32 z = (fx32)(((s64)a->x * b->y - (s64)a->y * b->x + 0x800) >> 12);
    out->x = x;
    out->y = y;
    out->z = z;
}

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */
#define W45_DIVCNT     (*(volatile u16 *)DSREG(0x04000280))
#define W45_DIV_RES64  (*(s64 *)DSREG(0x040002a0))
#define W45_SQRTCNT    (*(volatile u16 *)DSREG(0x040002b0))
#define W45_SQRT_RES   (*(u32 *)DSREG(0x040002b4))
#define W45_BUSY       0x8000
fx32 VEC_Mag(const VecFx32 *v) {
    s64 sq;
    sq = (s64)v->x * v->x;
    sq += (s64)v->y * v->y;
    sq += (s64)v->z * v->z;
    sq <<= 2;
    W45_SQRTCNT = 1;
    *(volatile u64 *)DSREG(0x040002b8) = sq;
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)(((s32)W45_SQRT_RES + 1) >> 1);
}

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

void VEC_Normalize(const VecFx32 *src, VecFx32 *dst) {
    s64 sq;
    s32 root;
    s64 inv;

    sq = (s64)src->x * src->x;
    sq += (s64)src->y * src->y;
    sq += (s64)src->z * src->z;
    W45_DIVCNT = 2;
    *(s64 *)DSREG(0x04000290) = (s64)1 << 56;
    *(s64 *)DSREG(0x04000298) = sq;
    W45_SQRTCNT = 1;
    *(s64 *)DSREG(0x040002b8) = sq << 2;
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

/* ARM9 hardware divider / sqrt unit (DSREG(0x04000280)..DSREG(0x040002bc)). */

fx32 VEC_Distance(const VecFx32 *a, const VecFx32 *b) {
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
    *(volatile u64 *)DSREG(0x040002b8) = sq;
    while (W45_SQRTCNT & W45_BUSY) {
    }
    return (fx32)(((s32)W45_SQRT_RES + 1) >> 1);
}

