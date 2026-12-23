/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021090cc[];
s32 Debug_Printf();

s32 iSAudioHeap_Clear(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x34) == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p0 + 0x10));
        return 1;
    }
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)((u8 *)p0 + 0x4);
    return 0;
}

#pragma thumb reset
