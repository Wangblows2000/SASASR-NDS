/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dPlttReleasePlttKey(u8 *p0) {
    *(u16 *)((u8 *)p0 + 0x32) = (*(u16 *)((u8 *)p0 + 0x32) & ~1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    return t0;
}

#pragma thumb reset
