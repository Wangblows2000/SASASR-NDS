// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
    u32 f1c;
    u32 f20;
} UnkStruct_0211dd74;

extern UnkStruct_0211dd74 sAossState;

void AOSS_MemSet(void *dst, s32 v, u32 n);
s32 RTC_GetTime(u32 *t);

u16 AOSS_Rand(void) {
    if (sAossState.f8 == 0) {
        u32 seed = 0;
        u32 t[3];
        AOSS_MemSet(t, seed, sizeof(t));
        if (RTC_GetTime(t) == 0) {
            seed += t[0] << 10;
            seed += t[1] << 3;
            seed += t[2];
        }
        sAossState.f18 = seed;
        sAossState.f1c = 0x5d588b65;
        sAossState.f20 = 0x269ec3;
        sAossState.f8 = 1;
    }
    sAossState.f18 = sAossState.f20 + sAossState.f1c * sAossState.f18;
    return ((sAossState.f18 >> 16) * 0x7fff) >> 16;
}

#pragma thumb reset
