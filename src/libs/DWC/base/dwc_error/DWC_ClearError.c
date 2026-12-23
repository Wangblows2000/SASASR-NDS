/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLastError_dwc_error[];

void DWC_ClearError(void) {
    if (*(u32 *)sLastError_dwc_error != 9) {
        *(u32 *)sLastError_dwc_error = 0;
        *(u32 *)((u8 *)sLastError_dwc_error + 0x4) = 0;
    }
}

#pragma thumb reset
