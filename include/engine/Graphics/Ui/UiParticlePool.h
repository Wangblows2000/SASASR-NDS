#ifndef ENGINE_GRAPHICS_UI_UIPARTICLEPOOL_H
#define ENGINE_GRAPHICS_UI_UIPARTICLEPOOL_H

#include <nitro/types.h>
#include "base.h"

typedef struct MATHRandContext32 MATHRandContext32;
typedef struct UiParticlePool UiParticlePool;

struct MATHRandContext32 {
    /* 000 */ u64 x;  /* state, starts with the seed */
    /* 008 */ u64 mul;  /* 5d588b656c078965 */
    /* 010 */ u64 add;  /* 269ec3 */
};

struct UiParticlePool {
    /* 000 */ u32 maxParticles;
    /* 004 */ u32 unk_4;
    /* 008 */ void *unk_8;  /* maxParticles * 8 bytes */
    /* 00c */ void *unk_c;  /* maxParticles * e bytes */
    /* 010 */ u32 unk_10;
    /* 014 */ void *texture;
    /* 018 */ u8 unk_18[0x18];  /* set up by 020699b0 */
};

#ifdef __cplusplus
extern "C" {
#endif

void MATH_InitRand32(MATHRandContext32 *ctx, u64 seed);
s32 UiParticlePool_ctor(u8 *p0, s32 p1, s32 p2);
s32 UiParticlePool_dtor(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIPARTICLEPOOL_H */
