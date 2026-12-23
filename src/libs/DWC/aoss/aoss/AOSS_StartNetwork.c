// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u32 f20;
} UnkStruct_0210d470;

extern UnkStruct_0210d470 sAossConnectionState;
extern u8 sAossSocketConfig[];
extern volatile s32 CPSMyIp;

u32 AOSS_HToNl(u32 v);
s32 SOC_Startup(void *p);
void OS_Sleep(s32 ms);

s32 AOSS_StartNetwork(u32 a, u32 b, u32 c) {
    sAossConnectionState.f18 = AOSS_HToNl(a);
    sAossConnectionState.f1c = AOSS_HToNl(b);
    sAossConnectionState.f20 = AOSS_HToNl(c);
    if (SOC_Startup(sAossSocketConfig) < 0) {
        return -1;
    }
    while (CPSMyIp == 0) {
        OS_Sleep(100);
    }
    return 0;
}

#pragma thumb reset
