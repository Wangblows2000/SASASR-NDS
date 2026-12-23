/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_mb_wm[];
s32 WM_Reset();
s32 MBi_CheckWmErrcode();

s32 MBi_CallReset(void) {
    s32 t0 = WM_Reset(*(u32 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0xc) + 0x508), *(u32 *)((u8 *)sWork_mb_wm + 0xc));
    MBi_CheckWmErrcode(1, t0);
    s32 v1 = t0;
    if (t0 == 2) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
