/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetPacketQueue_Peek(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x10) == 0) {
        return 0;
    }
    return (*(u32 *)((u8 *)p0 + 0x14) + *(u32 *)((u8 *)p0 + 0xc));
}

#pragma thumb reset
