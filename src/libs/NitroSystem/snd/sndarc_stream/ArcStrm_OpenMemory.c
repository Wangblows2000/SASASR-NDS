/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetFileAddress();
s32 MI_CpuCopy8();

s32 ArcStrm_OpenMemory(s32 p0, s32 p1) {
    s32 t0 = NNS_SndArcGetFileAddress(p1);
    *(u32 *)((u8 *)p0 + 0xac) = t0;
    MI_CpuCopy8(t0, ((u8 *)p0 + 0xb0), 0x40);
    return 1;
}

#pragma thumb reset
