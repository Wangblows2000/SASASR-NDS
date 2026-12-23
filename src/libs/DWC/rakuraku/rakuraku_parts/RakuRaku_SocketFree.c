// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/NitroSDK/os/os_mutex.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void RakuRaku_SocketFree(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        if ((s32)p2 > 0) {
            OS_LockMutex((OSMutex *)sRakuRakuMutex);
            ((s32 (*)())*(u32 *)((u8 *)((u8 *)&sRakuRaku) + 0xc))(p1);
            OS_UnlockMutex((s32)sRakuRakuMutex);
        }
    }
}

#pragma thumb reset
