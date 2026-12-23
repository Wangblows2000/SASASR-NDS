#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth.h"

#pragma thumb on

void DWC_Auth_SetServerUrl(s32 p0) {
    *(u32 *)((u8 *)&gAuthHttpParam_dwc_auth) = p0;
}

s32 DWC_Auth_GetServerUrl(void) {
    return *(u32 *)((u8 *)&gAuthHttpParam_dwc_auth);
}

#pragma thumb reset

