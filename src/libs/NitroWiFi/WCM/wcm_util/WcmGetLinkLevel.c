/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_GetSystemWork();

s32 WcmGetLinkLevel(s32 p0) {
    WCMi_GetSystemWork();
    if ((u32)(s32)p0 >= (u32)0x1c) {
        return 3;
    }
    if ((u32)(s32)p0 >= (u32)0x16) {
        return 2;
    }
    s32 v0 = 1;
    if ((u32)(s32)p0 < (u32)0x10) {
        v0 = 0;
    }
    return v0;
}

#pragma thumb reset
