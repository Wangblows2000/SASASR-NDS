/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_Noise_dtorBase();
s32 _ZdlPv();

s32 iSAL2_Sounder_deletingDtor(s32 p0) {
    iSAL2_Noise_dtorBase();
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
