/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckInitialized();
extern u8 sSystem_wm_system[];
s32 DC_InvalidateRange();

s32 WMi_CheckIdle(void) {
    s32 t0 = WMi_CheckInitialized();
    s32 v1 = t0;
    if (t0 == 0) {
        DC_InvalidateRange(*(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4), 2);
        if ((u32)*(u16 *)*(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4) <= (u32)1) {
            return 3;
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
