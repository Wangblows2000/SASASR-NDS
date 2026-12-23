#include <nitro/types.h>
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on
BOOL MBi_IsMultiBootParent(u8 *p) {
    if (*(u16 *)(p + 0x40) != 1 || !(p[0x4b] & 2))
        return FALSE;
    return TRUE;
}

void MB_SetSendVolatCallback(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x14) = p0;
    *(u32 *)((u8 *)((u8 *)&sGameInfoList_mb_gameinfo) + 0x10) = p1;
    ((s32 (*)())OS_RestoreInterrupts)(t0, ((u8 *)&sGameInfoList_mb_gameinfo));
}

void MB_SetUserVolatData(u32 id, const u8 *src, u32 len) {
    u8 *p = (*(MbParent_w48 *)&sGameInfoList_mb_gameinfo).list;
    s32 e;
    u32 i;
    if (p == NULL) {
        return;
    }
    while (*(u32 *)(p + 0x4b8) != id) {
        if (p == NULL) {
            return;
        }
        p = *(u8 **)(p + 0x4bc);
    }
    e = OS_DisableInterrupts();
    for (i = 0; i < len; i++) {
        p[0x4a8 + i] = src[i];
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset

