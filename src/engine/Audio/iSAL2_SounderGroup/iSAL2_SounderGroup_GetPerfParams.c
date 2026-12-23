/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL2_SounderGroup_GetPerfParams(s32 p0) {
    return (s32)((u8 *)p0 + 0xbc);
}

#pragma thumb reset
