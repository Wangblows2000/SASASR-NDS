#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_021205fc {
    u32 unk0;
    u32 unk4;
    u8 pad8[0x18 - 0x8];
    u64 tick;
} UnkStruct_021205fc;

extern UnkStruct_021205fc sMatchState_dwc_match;
u64 OS_GetTick(void);

void DWCi_SetMatchCnt(u32 a) {
    sMatchState_dwc_match.unk4 = a;
    sMatchState_dwc_match.tick = OS_GetTick();
}

#pragma thumb reset
