/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dTex4x4GetRequiredSize(u8 *p0) {
    if ((s32)p0 != 0) {
        return (*(u16 *)((u8 *)p0 + 0x1c) << 3);
    }
    return 0;
}

#pragma thumb reset
