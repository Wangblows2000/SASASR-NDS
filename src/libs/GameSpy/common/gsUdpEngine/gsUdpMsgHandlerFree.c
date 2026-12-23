/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayFree();

void gsUdpMsgHandlerFree(u8 *p0) {
    ArrayFree(*(u32 *)((u8 *)p0 + 0x20));
}

#pragma thumb reset
