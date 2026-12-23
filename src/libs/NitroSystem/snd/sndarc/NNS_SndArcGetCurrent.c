/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCurrent[];

s32 NNS_SndArcGetCurrent(void) {
    return *(u32 *)sCurrent;
}

#pragma thumb reset
