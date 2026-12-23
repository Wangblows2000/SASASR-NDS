/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNasLogin_dwc_naslogin[];
extern u8 sHttp_dwc_naslogin[];
s32 MI_CpuFill8();

void DWCi_NasLogin_Clear(void) {
    *(u32 *)sNasLogin_dwc_naslogin = 0;
    *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x8) = 0;
    *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x4) = 0;
    MI_CpuFill8(sHttp_dwc_naslogin, 0, 0x1c50);
}

#pragma thumb reset
