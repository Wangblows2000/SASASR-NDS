// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 AOSS_WcmCleanup(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sAossWcm) + 0x18);
    if (t1 == 3) {
        s32 t2 = ((s32 (*)())WCM_CleanupAsync)(t1);
        if (t2 != 3) {
            ((s32 (*)())OS_RestoreInterrupts)(t0);
            return 0;
        }
        *(u32 *)((u8 *)((u8 *)&sAossWcm) + 0x18) = 2;
        ((s32 (*)())OS_RestoreInterrupts)(t0, 2);
        return 1;
    }
    s32 t3 = ((s32 (*)())AOSS_WcmReturnToIdle)(t1);
    if (t3 == 1) {
        *(u32 *)((u8 *)((u8 *)&sAossWcm) + 0x18) = 2;
        ((s32 (*)())OS_RestoreInterrupts)(t0, 2);
        return 1;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0);
    return 0;
}

#pragma thumb reset
