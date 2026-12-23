/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_Alloc();

s32 iSAL1_AudioManager_DS_AllocSeqHeap(s32 p0) {
    s32 t0 = Audio_Alloc(1, 0x20800, 1);
    *(u32 *)((u8 *)p0 + 0x214) = t0;
    return 0;
}

#pragma thumb reset
