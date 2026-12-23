#include <nitro/types.h>
#include "engine/Sprite/ScreenInfo.h"
#include "libs/NitroSystem/g2d/g2d_NSC_load.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 ScreenInfo_ctor(u8 *p0, s32 p1) {
    *(u32 *)p0 = 0;
    NNS_G2dGetUnpackedScreenData(p1, p0);
    return (s32)p0;
}

#pragma thumb reset
