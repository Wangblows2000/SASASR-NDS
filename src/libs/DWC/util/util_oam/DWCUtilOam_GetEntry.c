#include <nitro/types.h>

#pragma thumb on

extern u8 *sWork_util_oam;

void *DWCUtilOam_GetEntry(s32 a, s32 b) {
    return sWork_util_oam + (a << 10) + (b << 3);
}

#pragma thumb reset
