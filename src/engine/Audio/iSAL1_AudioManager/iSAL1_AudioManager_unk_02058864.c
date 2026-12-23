/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_unk_02058864(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xc8) = 0;
    return 0;
}

#pragma thumb reset
