/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAudioHeap_Lock();

s32 iSAL1_AudioManager_LockGameHeaps(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0xe0) != 2) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd4);
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)(t0 + 0x34) == 0) {
        return 1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t1 == 0) {
        return 1;
    }
    s32 t2 = *(u8 *)(t1 + 0x34);
    if (t2 == 1) {
        return 1;
    }
    iSAudioHeap_Lock(t1, t2);
    iSAudioHeap_Lock(*(u32 *)((u8 *)p0 + 0xd0));
    return 0;
}

#pragma thumb reset
