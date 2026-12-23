/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioHeapMan[];

s32 iSAudioHeapMan_SetActiveDataHeap(s32 p0) {
    if ((s32)p0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)gAudioHeapMan + 0x14) = p0;
    return 0;
}

#pragma thumb reset
