/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Audio_Alloc();
extern u8 gAudioHeapMan[];

s32 iSAudioHeapMan_Init(s32 p0) {
    s32 t0 = Audio_Alloc(4, p0, 0);
    *(u32 *)((u8 *)gAudioHeapMan + 0x10) = t0;
    if (t0 == 0) {
        return 1;
    }
    *(u32 *)((u8 *)gAudioHeapMan + 0xc) = p0;
    *(u32 *)((u8 *)gAudioHeapMan + 0x8) = 0;
    return 0;
}

#pragma thumb reset
