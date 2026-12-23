/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gAuthHttpParam_dwc_auth[];

void DWC_Auth_SetServerUrl(s32 p0) {
    *(u32 *)gAuthHttpParam_dwc_auth = p0;
}

#pragma thumb reset
