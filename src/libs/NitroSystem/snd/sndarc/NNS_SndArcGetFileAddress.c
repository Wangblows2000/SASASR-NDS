/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCurrent[];

s32 NNS_SndArcGetFileAddress(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)sCurrent + 0x90);
    if ((u32)(s32)p0 >= (u32)*(u32 *)((u8 *)*(u32 *)(*(u32 *)sCurrent + 0x90) + 0x8)) {
        return 0;
    }
    return *(u32 *)((u8 *)(t0 + ((s32)p0 << 4)) + 0x14);
}

#pragma thumb reset
