/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndPlayerStopSeq();

s32 iSAL1_AudioManager_DS_StopSeq(s32 p0) {
    NNS_SndPlayerStopSeq(((u8 *)p0 + 0x210), 0xf);
    return 0;
}

#pragma thumb reset
