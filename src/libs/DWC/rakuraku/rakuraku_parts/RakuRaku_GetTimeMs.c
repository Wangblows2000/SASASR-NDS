#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on
u64 RakuRaku_GetTimeMs(void) {
    return _ll_udiv(OS_GetTick() << 6, 0x82ea);
}
#pragma thumb reset
