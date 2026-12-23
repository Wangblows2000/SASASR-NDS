/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_AudioManager_GetMasterAttenuation(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x92) == 1) {
        return 0x2710;
    }
    return *(u16 *)((u8 *)p0 + 0x90);
}

#pragma thumb reset
