/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTransWork_dwc_transport[];
s32 MI_CpuFill8();
s32 DWCi_SetKeepAliveTimeout();
s32 DWCi_InitSendQueue();

void DWCi_InitTransport(s32 p0) {
    *(u32 *)sTransWork_dwc_transport = p0;
    MI_CpuFill8(p0, 0, 0x728);
    *(u16 *)((u8 *)*(u32 *)sTransWork_dwc_transport + 0x720) = 0x5b9;
    DWCi_SetKeepAliveTimeout(0x4e20, 0x5b9);
    DWCi_InitSendQueue();
}

#pragma thumb reset
