/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLastError_dwc_error[];

void DWCi_SetError(s32 p0, s32 p1) {
    if (*(u32 *)sLastError_dwc_error != 9) {
        *(u32 *)sLastError_dwc_error = p0;
        *(u32 *)((u8 *)sLastError_dwc_error + 0x4) = p1;
    }
}

#pragma thumb reset
