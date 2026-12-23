#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"

#pragma thumb on

void AOSS_MakePacketIds(s32 n, AossPacketId *e, const void *src) {
    s32 i;
    for (i = 0; i < n; i++) {
        AOSS_MemCpy((s32)e->macAddress, (s32)src, 6);
        e->number = AOSS_Rand();
        e->number = AOSS_HToNs(*(volatile u16 *)&e->number);
        e++;
    }
}

s32 AOSS_SetProgress(s32 p0) {
    if ((s32)p0 == -1) {
        *(u32 *)((u8 *)((u8 *)&sAossConnectionState) + 0x4) = p0;
        return 0;
    }
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sAossConnectionState) + 0x4);
    if (t0 != (s32)p0) {
        *(u32 *)((u8 *)((u8 *)&sAossConnectionState) + 0x4) = p0;
        s32 t1 = ((s32 (*)())AOSS_CallProgressCallback)(p0, ((u8 *)&sAossConnectionState), t0);
        return t1;
    }
    return 0;
}

#pragma thumb reset

