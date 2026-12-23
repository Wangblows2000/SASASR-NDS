/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mb_wm[];
s32 MB_StartParentCore();

void MB_StartParentFromIdle(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWork_mb_wm + 0x10);
    *(u32 *)((u8 *)t0 + 0x1320) = 1;
    MB_StartParentCore(p0, 0x1320, t0);
}

#pragma thumb reset
