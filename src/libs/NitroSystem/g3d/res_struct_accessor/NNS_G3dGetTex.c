/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_G3dGetTex(u8 *p0) {
    s32 t0 = ((s32)p0 + *(u16 *)((u8 *)p0 + 0xc));
    if (*(u16 *)((u8 *)p0 + 0xe) == 1) {
        if (*(u32 *)p0 == 0x30585442) {
            return ((s32)p0 + *(u32 *)t0);
        }
        return 0;
    }
    return ((s32)p0 + *(u32 *)((u8 *)t0 + 0x4));
}

#pragma thumb reset
