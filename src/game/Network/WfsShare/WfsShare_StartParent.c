/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WFS_Start();

void WfsShare_StartParent(u8 *p0) {
    WFS_Start();
    *(u8 *)((u8 *)p0 + 0x15) = 1;
}

#pragma thumb reset
