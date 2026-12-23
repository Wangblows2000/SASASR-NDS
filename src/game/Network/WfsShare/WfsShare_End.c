/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_End();

void WfsShare_End(u8 *p0) {
    WFS_End();
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u8 *)((u8 *)p0 + 0x15) = 0;
    *(u8 *)((u8 *)p0 + 0x14) = 0;
}

#pragma thumb reset
