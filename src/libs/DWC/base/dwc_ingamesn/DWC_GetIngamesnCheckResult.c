/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIngamesnCheckResult_dwc_auth[];

s32 DWC_GetIngamesnCheckResult(void) {
    return *(u32 *)sIngamesnCheckResult_dwc_auth;
}

#pragma thumb reset
