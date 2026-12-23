/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_LockMutex();
s32 BlockHeap_Contains();
s32 OS_UnlockMutex();

s32 LockedHeap_Contains(s32 p0, s32 p1) {
    OS_LockMutex(((u8 *)p0 + 0x24));
    s32 t0 = BlockHeap_Contains(((u8 *)p0 + 0x8), p1);
    OS_UnlockMutex(((u8 *)p0 + 0x24));
    return t0;
}

#pragma thumb reset
