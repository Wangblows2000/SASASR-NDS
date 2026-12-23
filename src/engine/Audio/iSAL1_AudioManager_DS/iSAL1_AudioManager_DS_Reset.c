/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_Reset();

void iSAL1_AudioManager_DS_Reset(s32 p0) {
    iSAL1_AudioManager_Reset();
    *(u32 *)((u8 *)p0 + 0x168) = 0;
}

#pragma thumb reset
