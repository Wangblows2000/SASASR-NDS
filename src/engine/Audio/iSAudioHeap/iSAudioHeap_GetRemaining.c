/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAudioHeap_GetRemaining(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0xc) - *(u32 *)((u8 *)p0 + 0x4)));
}

#pragma thumb reset
