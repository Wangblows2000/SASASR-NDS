/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetLowEntropyData();
s32 CPS_SslAddRandomSeed();
s32 OS_LockMutex();
s32 OS_UnlockMutex();
s32 OS_Sleep();

s32 DWCi_Http_CheckAbort(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x1130) == 1) {
        OS_GetLowEntropyData(((u8 *)p0 + 0x1a10));
        CPS_SslAddRandomSeed(((u8 *)p0 + 0x1a10), 0x20);
    }
    OS_LockMutex(((u8 *)p0 + 0x1c34));
    if (*(u32 *)((u8 *)p0 + 0x1c4c) == 1) {
        OS_UnlockMutex(((u8 *)p0 + 0x1c34));
        return 0;
    }
    OS_UnlockMutex(((u8 *)p0 + 0x1c34));
    OS_Sleep(0xa);
    return 1;
}

#pragma thumb reset
