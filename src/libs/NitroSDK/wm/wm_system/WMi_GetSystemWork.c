/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSystem_wm_system[];

s32 WMi_GetSystemWork(void) {
    return *(u32 *)((u8 *)sSystem_wm_system + 0x4);
}

#pragma thumb reset
