#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

W33Conn *DWCi_GetTransConnection(u8 aid);
u64 OS_GetTick(void);

void DWCi_ResetLastRecvTick(u8 aid) {
    u64 t = OS_GetTick();
    *(u64 *)DWCi_GetTransConnection(aid)->time2 = t;
}

#pragma thumb reset
