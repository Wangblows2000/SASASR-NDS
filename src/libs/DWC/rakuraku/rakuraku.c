#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma thumb on

s32 RakuRaku_PopMessage(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x6c);
    s32 v2;
    if (*(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x68) == t1) {
        v2 = 0;
    } else {
        s32 t3 = *(u32 *)((u8 *)sRakuRakuMessages + (t1 << 2));
        *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x6c) = (t1 + 0x1);
        if ((t1 + 0x1) >= 4) {
            *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x6c) = 0;
        }
        v2 = t3;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

void RakuRaku_PushMessage(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x68);
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x6c);
    s32 t2 = (*(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x68) + 0x1);
    if (t2 != t1) {
        if (t0 != (t1 + 0x3)) {
            *(u32 *)((u8 *)sRakuRakuMessages + (t0 << 2)) = p0;
            *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x68) = t2;
            if (t2 >= 4) {
                *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x68) = 0;
            }
        }
    }
}

void RakuRaku_OnAlarm(s32 p0) {
    ((s32 (*)())RakuRaku_PushMessage)(p0, 0);
}

#pragma thumb reset

