/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G2dGetAnimSequenceByIdx(u8 *p0, s32 p1) {
    if ((u32)*(u16 *)p0 > (u32)(s32)p1) {
        return (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 << 4));
    }
    return 0;
}

#pragma thumb reset
