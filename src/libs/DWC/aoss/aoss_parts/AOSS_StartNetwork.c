// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct UnkStruct_0210d470 UnkStruct_0210d470;

struct UnkStruct_0210d470 {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u32 f20;
};

#pragma thumb on

s32 AOSS_StartNetwork(u32 a, u32 b, u32 c) {
    (*(UnkStruct_0210d470 *)&sAossConnectionState).f18 = AOSS_HToNl(a);
    (*(UnkStruct_0210d470 *)&sAossConnectionState).f1c = AOSS_HToNl(b);
    (*(UnkStruct_0210d470 *)&sAossConnectionState).f20 = AOSS_HToNl(c);
    if (((s32 (*)(void *))SOC_Startup)(sAossSocketConfig) < 0) {
        return -1;
    }
    while (CPSMyIp == 0) {
        OS_Sleep(100);
    }
    return 0;
}

#pragma thumb reset
