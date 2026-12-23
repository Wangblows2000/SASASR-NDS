#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wlan.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

void AOSS_Sleep(void) {
    ((s32 (*)())OS_Sleep)();
}

s32 AOSS_CallProgressCallback(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sAossDriver + 0x4);
    if (t0 != 0) {
        ((s32 (*)())t0)(p0, t0);
    }
    return 0;
}

#pragma thumb reset

