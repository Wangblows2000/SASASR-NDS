#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"

#pragma thumb on

void AOSS_SwapHalves(s32 p0, s32 p1, s32 p2) {
    AOSS_MemCpy(p2, ((s32)p0 + ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1)), ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1));
    AOSS_MemCpy(((s32)p2 + ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1)), p0, ((s32)((s32)p1 + ((u32)(s32)p1 >> 0x1f)) >> 1));
    AOSS_MemCpy(p0, p2, p1);
}

s32 AOSS_SocketAlloc(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        s32 t0 = ((s32 (*)())*(u32 *)sAossDriver)(p1);
        return t0;
    }
    return 0;
}

void AOSS_SocketFree(s32 p0, s32 p1) {
    ((s32 (*)())*(u32 *)data_0211eb4c)(p1);
}

#pragma thumb reset

