/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MBi_ParentCallback();
s32 WM_SetIndCallback();
s32 MBi_CheckWmErrcode();
extern u8 sWmParam_mb_wm[];
s32 WM_SetLifeTime();

void MBi_StartParentSetup(void) {
    s32 t0 = WM_SetIndCallback((u32)MBi_ParentCallback);
    MBi_CheckWmErrcode(0x80, t0);
    s32 t1 = WM_SetLifeTime((u32)MBi_ParentCallback, *(u16 *)((u8 *)sWmParam_mb_wm + 0x4), *(u16 *)((u8 *)sWmParam_mb_wm + 0x2), *(u16 *)((u8 *)sWmParam_mb_wm + 0x6), *(u16 *)sWmParam_mb_wm);
    MBi_CheckWmErrcode(0x1d, t1);
}

#pragma thumb reset
