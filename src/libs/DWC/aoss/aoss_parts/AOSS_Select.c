// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/soc.h"

#pragma thumb on

void AOSS_Select(void *unused, UnkStruct_02077bf4 *src, u32 x, u32 y, s32 *t) {
    UnkStruct_02077bf4 tmp = *src;
    u64 sum = 0;
    sum += ((u64)(s64)t[0] * 0x1ff6210ULL) >> 6;
    sum += ((u64)(s64)t[1] * 0x1ff6210ULL) >> 6;
    SOC_Poll((UnkStruct_PollFd *)&tmp, 1, sum);
}

#pragma thumb reset
