/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Channel_dtorBase();

s32 iSAL1_Channel_DS_dtor(s32 p0) {
    iSAL1_Channel_dtorBase();
    return (s32)p0;
}

#pragma thumb reset
