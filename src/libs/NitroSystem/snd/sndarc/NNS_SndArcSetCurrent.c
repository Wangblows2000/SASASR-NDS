/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCurrent[];

s32 NNS_SndArcSetCurrent(s32 p0) {
    s32 t0 = *(u32 *)sCurrent;
    *(u32 *)sCurrent = p0;
    return t0;
}

#pragma thumb reset
