/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNasLogin_dwc_naslogin[];

s32 DWCi_NasLogin_GetErrorCode(void) {
    return *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x4);
}

#pragma thumb reset
