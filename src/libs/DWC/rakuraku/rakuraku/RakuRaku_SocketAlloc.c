// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sRakuRakuMutex[];
s32 OS_LockMutex();
extern u8 sRakuRaku[];
s32 OS_UnlockMutex();

s32 RakuRaku_SocketAlloc(s32 p0, s32 p1) {
    if ((s32)p1 > 0) {
        OS_LockMutex(sRakuRakuMutex);
        s32 t0 = ((s32 (*)())*(u32 *)((u8 *)sRakuRaku + 0x4))(p1);
        OS_UnlockMutex(sRakuRakuMutex);
        return t0;
    }
    return 0;
}

#pragma thumb reset
