/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_GetSystemWork();
s32 WMi_CheckStateEx();
s32 DC_InvalidateRange();

s32 WM_GetMPSendBufferSize(void) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckStateEx(2, 7, 8);
    if (t1 != 0) {
        return 0;
    }
    DC_InvalidateRange((*(u32 *)((u8 *)t0 + 0x4) + 0xc), 4);
    s32 t2 = *(u32 *)((u8 *)t0 + 0x4);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0xc) == 1) {
        return 0;
    }
    DC_InvalidateRange((t2 + 0x3c), 4);
    return ((*(u16 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0x3c) + 0x1f) & ~0x1f);
}

#pragma thumb reset
