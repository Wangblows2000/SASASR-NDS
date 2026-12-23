// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroSDK/rtc/external.h"

typedef struct UnkStruct_0211dd74_AOSS_Rand UnkStruct_0211dd74_AOSS_Rand;

struct UnkStruct_0211dd74_AOSS_Rand {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
    u32 f1c;
    u32 f20;
};

#pragma thumb on

u16 AOSS_Rand(void) {
    if ((*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f8 == 0) {
        u32 seed = 0;
        u32 t[3];
        ((void (*)(void *, s32, u32))AOSS_MemSet)(t, seed, sizeof(t));
        if (RTC_GetTime((s32)t) == 0) {
            seed += t[0] << 10;
            seed += t[1] << 3;
            seed += t[2];
        }
        (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f18 = seed;
        (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f1c = 0x5d588b65;
        (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f20 = 0x269ec3;
        (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f8 = 1;
    }
    (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f18 = (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f20 + (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f1c * (*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f18;
    return (((*(UnkStruct_0211dd74_AOSS_Rand *)&sAossState).f18 >> 16) * 0x7fff) >> 16;
}

#pragma thumb reset
