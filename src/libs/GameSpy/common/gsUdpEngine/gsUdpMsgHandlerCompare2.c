/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcmp();

void gsUdpMsgHandlerCompare2(s32 p0, s32 p1) {
    memcmp(((u8 *)p0 + 0x10), ((u8 *)p1 + 0x10), 0x10);
}

#pragma thumb reset
