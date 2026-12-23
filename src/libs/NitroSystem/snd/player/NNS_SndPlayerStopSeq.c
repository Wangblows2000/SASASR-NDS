/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_SndPlayerStopSeq();

void NNS_SndPlayerStopSeq(u8 *p0) {
    NNSi_SndPlayerStopSeq(*(u32 *)p0);
}

#pragma thumb reset
