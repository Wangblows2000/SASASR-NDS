/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_LockMutex();
s32 BlockHeap_Free();
s32 OS_UnlockMutex();

void LockedHeap_Free(s32 p0, s32 p1) {
    OS_LockMutex(((u8 *)p0 + 0x24));
    BlockHeap_Free(((u8 *)p0 + 0x8), p1);
    OS_UnlockMutex(((u8 *)p0 + 0x24));
}

#pragma thumb reset
