/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckInitialized();
extern u8 sSystem_wm_system[];

s32 WMi_GetStatusAddress(void) {
    s32 t0 = WMi_CheckInitialized();
    if (t0 != 0) {
        return 0;
    }
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sSystem_wm_system + 0x4) + 0x4);
}

#pragma thumb reset
