// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/soc.h"

#pragma thumb on
s32 RakuRaku_SendTo(void *s, const SOCSockAddrIn *sa, s32 unused, const void *buf, s32 len) {
    s32 r = SOC_SendTo(s, buf, len, 0, (const UnkStruct_SockAddr *)sa); if (r < 0) { return -4; } return r;
}
#pragma thumb reset
