#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void MBi_SetMaxScanTime(u32 v);
s32 WM_Initialize(void *a, u32 b, u16 c);
void WM_SetIndCallback(u32 a);
void MBi_StartParentSetup(void);

s32 MBi_StartCommon(void) {
    s32 r;
    *(u16 *)(sWork_mb_wm.work + 0x528) = 0;
    *(u16 *)(sWork_mb_wm.work + 0x52a) = 0;
    *(u16 *)(sWork_mb_wm.work + 0x526) = 0;
    *(u16 *)(sWork_mb_wm.work + 0x548) = 0;
    MBi_SetMaxScanTime(0x1e);
    if (*(u32 *)(sWork_mb_wm.p10 + 0x1320) == 0) {
        do {
            r = WM_Initialize(sWork_mb_wm.p4, *(u32 *)(sWork_mb_wm.work + 0x508), sWork_mb_wm.h0);
        } while (r == 4);
        if (r != 2) {
            return 8;
        }
        WM_SetIndCallback(*(u32 *)(sWork_mb_wm.work + 0x508));
        sWork_mb_wm.work[0x50d] = 1;
        return 0;
    }
    WM_SetIndCallback(*(u32 *)(sWork_mb_wm.work + 0x508));
    sWork_mb_wm.work[0x50d] = 1;
    MBi_StartParentSetup();
    return 0;
}

#pragma thumb reset
