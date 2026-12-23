/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSystem_wm_system[];

void WMi_SetCallbackTable(s32 p0, s32 p1) {
    *(u32 *)((u8 *)(*(u32 *)((u8 *)sSystem_wm_system + 0x4) + ((s32)p0 << 2)) + 0x18) = p1;
}

#pragma thumb reset
