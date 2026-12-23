/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021090cc[];
s32 Debug_Printf();

s32 iSAudioHeap_GiveRemainingTo(u8 *p0, u8 *p1) {
    if ((s32)p1 == (s32)p0) {
        return 1;
    }
    if ((s32)p1 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)p0 + 0x34) == 0) {
        return 1;
    }
    if (*(u32 *)((u8 *)p1 + 0x8) != 0) {
        return 1;
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p1 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) - (*(u32 *)((u8 *)p0 + 0xc) - *(u32 *)((u8 *)p0 + 0x4)));
    s32 t2 = *(u8 *)((u8 *)p1 + 0x34);
    *(u32 *)((u8 *)p1 + 0x4) = t0;
    if (t2 == 1) {
        Debug_Printf(data_021090cc, ((u8 *)p1 + 0x10), t0, t1);
    } else {
        *(u32 *)((u8 *)p1 + 0xc) = t0;
    }
    return 0;
}

#pragma thumb reset
