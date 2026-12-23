/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAuthHttpParam_dwc_auth[];

s32 DWC_Auth_GetServerUrl(void) {
    return *(u32 *)gAuthHttpParam_dwc_auth;
}

#pragma thumb reset
