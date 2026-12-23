/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dGetUnpackedScreenData();

s32 ScreenInfo_ctor(u8 *p0, s32 p1) {
    *(u32 *)p0 = 0;
    NNS_G2dGetUnpackedScreenData(p1, p0);
    return (s32)p0;
}

#pragma thumb reset
