#include <nitro/types.h>
#include "engine/Graphics/Ui/UiParticlePool.h"

#pragma thumb on
void MATH_InitRand32(MATHRandContext32 *ctx, u64 seed) {
    ctx->x = seed;
    ctx->mul = 0x5D588B656C078965ULL;
    ctx->add = 0x269EC3ULL;
}

s32 _Znam();

s32 UiParticlePool_ctor(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = p2;
    s32 t0 = _Znam(((s32)p1 << 3));
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    s32 t1 = _Znam((*(u32 *)p0 * 0xe), *(u32 *)p0);
    *(u32 *)((u8 *)p0 + 0xc) = t1;
    MATH_InitRand32((MATHRandContext32 *)((u8 *)p0 + 0x18), 0);
    return (s32)p0;
}

s32 _ZdaPv();

s32 UiParticlePool_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        _ZdaPv(t0);
        *(u32 *)((u8 *)p0 + 0x8) = 0;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xc);
    if (t1 != 0) {
        _ZdaPv(t1);
        *(u32 *)((u8 *)p0 + 0xc) = 0;
    }
    return (s32)p0;
}

#pragma thumb reset

