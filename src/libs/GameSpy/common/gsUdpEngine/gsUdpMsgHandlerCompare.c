/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcmp();

void gsUdpMsgHandlerCompare(s32 p0, s32 p1) {
    memcmp(p0, p1, 0x10);
}

#pragma thumb reset
