/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_sound[];
s32 NNS_SndPlayerStopSeq();

void DWCUtilSound_StopSe(void) {
    NNS_SndPlayerStopSeq((*(u32 *)sWork_util_sound + 0xa0), 0);
}

#pragma thumb reset
