/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAudioHeapMan[];

s32 iSAudioHeapMan_GetActiveDataHeapId(void) {
    s32 t0 = *(u32 *)((u8 *)gAudioHeapMan + 0x14);
    if (t0 == 0) {
        return 0;
    }
    return *(u32 *)((u8 *)t0 + 0x30);
}

#pragma thumb reset
