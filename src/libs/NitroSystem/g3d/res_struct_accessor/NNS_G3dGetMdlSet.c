/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dGetMdlSet(u8 *p0) {
    return ((s32)p0 + *(u32 *)((u8 *)p0 + *(u16 *)((u8 *)p0 + 0xc)));
}

#pragma thumb reset
