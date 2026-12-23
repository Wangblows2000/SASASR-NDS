#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

u8 DWCi_GetConnectionAid(void *p);
u8 DWC_GetMyAID(void);
W33Conn *DWCi_GetTransConnection(u8 aid);
u64 OS_GetTick(void);

void DWCi_UpdateLastRecvTick(void *p) {
    u8 aid = DWCi_GetConnectionAid(p);
    u64 t;
    if (aid < 32 && aid != DWC_GetMyAID()) {
        t = OS_GetTick();
        *(u64 *)DWCi_GetTransConnection(aid)->time2 = t;
    }
}

#pragma thumb reset
