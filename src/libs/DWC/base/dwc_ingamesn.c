#include <nitro/types.h>
#include "libs/DWC/base/dwc_ingamesn.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 DWC_GetIngamesnCheckResult(void) {
    return *(u32 *)sIngamesnCheckResult_dwc_auth;
}

#pragma thumb reset
