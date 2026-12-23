/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAudioHeap_Lock(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 0) {
        *(u8 *)((u8 *)p0 + 0x34) = 1;
        return 0;
    }
    return 1;
}

#pragma thumb reset
