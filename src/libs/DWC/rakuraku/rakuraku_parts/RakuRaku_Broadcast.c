// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroWiFi/SOC/socl_resolve.h"

typedef struct UnkStruct_02079838 UnkStruct_02079838;

struct UnkStruct_02079838 {
    u32 f0;
    u8 f4;
    u8 f5;
    u16 f6;
    s32 f8;
};

#pragma thumb on

void RakuRaku_Broadcast(void *a, void *b, void *c) {
    UnkStruct_02079838 s;
    s.f4 = 8;
    s.f5 = 2;
    s.f8 = -1;
    s.f6 = 0x1e6;
    SOC_U32to4U8((s32)SOCL_GetHostID(), (u8 *)&s.f0);
    RakuRaku_SendTo(a, (const SOCSockAddrIn *)&s.f4, (s32)&s, b, (s32)c);
}

#pragma thumb reset
