/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_sound[];
s32 NNS_SndArcPlayerStartSeqArc();

void DWCUtilSound_PlaySe(s32 p0) {
    NNS_SndArcPlayerStartSeqArc((*(u32 *)sWork_util_sound + 0xa0), 0, p0);
}

#pragma thumb reset
