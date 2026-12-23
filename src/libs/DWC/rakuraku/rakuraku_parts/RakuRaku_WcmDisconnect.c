// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 RakuRaku_WcmDisconnect(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x2c);
    if (t1 == 7) {
        s32 t2 = ((s32 (*)())WCM_DisconnectAsync)(t1);
        if (t2 == 3) {
            *(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0x2c) = 4;
            ((s32 (*)())OS_RestoreInterrupts)(t0, 4);
            return 1;
        }
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0);
    return 0;
}

#pragma thumb reset
