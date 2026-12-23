/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFades_util_fade[];

s32 DWCUtilFade_IsActive(s32 p0) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 1) {
        v0 = *(u32 *)sFades_util_fade;
    } else {
        v0 = (*(u32 *)sFades_util_fade + 0xc);
    }
    return *(u8 *)((u8 *)v0 + 0x9);
}

#pragma thumb reset
