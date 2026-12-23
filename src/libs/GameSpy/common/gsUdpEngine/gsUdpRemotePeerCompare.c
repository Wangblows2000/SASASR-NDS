/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpRemotePeerCompare(u8 *p0, u8 *p1) {
    if (*(u32 *)p0 != *(u32 *)p1) {
        return 1;
    }
    if (*(u16 *)((u8 *)p0 + 0x4) != *(u16 *)((u8 *)p1 + 0x4)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
