// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroSDK/os/os_system.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 WCM_Finish(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    if (t1 == 0) {
        ((s32 (*)())OS_RestoreInterrupts)(t0);
        return 1;
    }
    s32 t2 = *(u8 *)((u8 *)t1 + 0x12de);
    if (t2 != 1) {
        ((s32 (*)())OS_RestoreInterrupts)(t0, t2);
        return 1;
    }
    *(u32 *)((u8 *)wcmw + 0x4) = 0;
    ((s32 (*)())OS_RestoreInterrupts)(t0, 0);
    return 0;
}

#pragma thumb reset
