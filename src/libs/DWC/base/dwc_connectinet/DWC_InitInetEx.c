/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInet_dwc_connectinet[];
s32 MI_CpuFill8();
s32 CPS_SetSslHandshakePriority();

void DWC_InitInetEx(u8 *p0, s32 p1, s32 p2, s32 p3) {
    if (*(u32 *)((u8 *)sInet_dwc_connectinet + 0x4) == 0) {
        MI_CpuFill8(p0, 0, 0x68);
        *(u16 *)((u8 *)p0 + 0xa) = 1;
        *(u16 *)((u8 *)p0 + 0x4) = 1;
        *(u16 *)((u8 *)p0 + 0x8) = p1;
        *(u16 *)((u8 *)p0 + 0x6) = 0;
        *(u8 *)((u8 *)p0 + 0x11) = 0;
        *(u32 *)((u8 *)p0 + 0x14) = 0;
        *(u8 *)((u8 *)p0 + 0x10) = 0;
        *(u32 *)((u8 *)sInet_dwc_connectinet + 0x4) = (u32)p0;
        CPS_SetSslHandshakePriority(p3);
    }
}

#pragma thumb reset
