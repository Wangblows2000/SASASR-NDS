/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gt2GetOutgoingBufferFreeSpace(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x54) - *(u32 *)((u8 *)p0 + 0x58));
}

#pragma thumb reset
