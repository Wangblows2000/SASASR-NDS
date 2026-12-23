/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void WFSi_FreeAligned(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x18))(*(u32 *)((u8 *)p0 + 0x1c), 0, ((s32)p1 - *(u32 *)((u8 *)p1 + -0x4)));
    }
}

#pragma thumb reset
