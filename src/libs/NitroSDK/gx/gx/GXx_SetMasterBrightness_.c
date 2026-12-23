#include <nitro/types.h>

#pragma thumb on

void GXx_SetMasterBrightness_(u16 *dst, s32 v) {
    if (v == 0) {
        *dst = 0;
    } else if (v > 0) {
        *dst = v | 0x4000;
    } else {
        *dst = -v | 0x8000;
    }
}

#pragma thumb reset
