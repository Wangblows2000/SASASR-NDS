/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsUdpRemotePeerCompare2(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p0 + 0x8) != *(u32 *)((u8 *)p1 + 0x8)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
