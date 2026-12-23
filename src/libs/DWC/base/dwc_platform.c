#include <nitro/types.h>
#include "libs/DWC/base/dwc_platform.h"

#pragma thumb on

u64 DWCi_unk_020759a0(void) {
    return 0;
}

s32 DWCi_GetPlatformName(void) {
    return (s32)data_0210d3e8;
}

#pragma thumb reset

