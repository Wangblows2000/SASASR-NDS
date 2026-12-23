// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRakuRakuMutex[];
s32 OS_LockMutex();
extern u8 sRakuRaku[];
s32 OS_UnlockMutex();

void RakuRaku_SocketFree(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        if ((s32)p2 > 0) {
            OS_LockMutex(sRakuRakuMutex);
            ((s32 (*)())*(u32 *)((u8 *)sRakuRaku + 0xc))(p1);
            OS_UnlockMutex(sRakuRakuMutex);
        }
    }
}

#pragma thumb reset
