/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sLastError_dwc_error[];

s32 DWCi_IsError(void) {
    if (*(u32 *)sLastError_dwc_error != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
