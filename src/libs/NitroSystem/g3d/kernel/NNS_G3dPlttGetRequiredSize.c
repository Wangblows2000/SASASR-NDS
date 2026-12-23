/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dPlttGetRequiredSize(u8 *p0) {
    if ((s32)p0 != 0) {
        return (*(u16 *)((u8 *)p0 + 0x30) << 3);
    }
    return 0;
}

#pragma thumb reset
