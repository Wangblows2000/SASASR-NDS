#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u64 OS_GetTick(void);

void DWCi_ResetPolling(void) {
    u64 t;
    DWCi_GetMatchCnt()->unk62E = 0;
    t = OS_GetTick();
    DWCi_GetMatchCnt()->unk670 = t;
}

#pragma thumb reset
