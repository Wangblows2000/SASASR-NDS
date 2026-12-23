#include <nitro/types.h>
#include "libs/DWC/common/dwc_common.h"

#pragma thumb on

s32 DWCi_WStrLen(const u16 *s) {
    s32 i = 0;
    while (s[i] != 0) {
        i++;
    }
    return i;
}

#pragma thumb reset
