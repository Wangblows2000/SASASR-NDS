// bss: 0x02120424-0x0212043c
#include <nitro/types.h>
#include "base.h"

typedef struct MATHRandContext32 MATHRandContext32;

struct MATHRandContext32 {
    /* 000 */ u64 x;  /* state, starts with the seed */
    /* 008 */ u64 mul;  /* 5d588b656c078965 */
    /* 010 */ u64 add;  /* 269ec3 */
};

#pragma thumb on

MATHRandContext32 sRandom_dwc_common = {0};

void OS_GetMacAddress(u64 *mac);
u64 OS_GetTick(void);

static inline u32 Next(MATHRandContext32 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

u32 DWCi_GetMathRand32(u32 max) {
    if (sRandom_dwc_common.x == 0 && sRandom_dwc_common.mul == 0 && sRandom_dwc_common.add == 0) {
        u64 seed;
        u64 tick;
        OS_GetMacAddress(&seed);
        tick = OS_GetTick();
        seed = ((seed >> 24) & 0xffffff) | (tick << 24);
        sRandom_dwc_common.x = seed;
        sRandom_dwc_common.mul = 0x5d588b656c078965ULL;
        sRandom_dwc_common.add = 0x269ec3;
    }
    return Next(&sRandom_dwc_common, max);
}

#pragma thumb reset
