/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void BufferAddByte(u8 *p0, s32 p1, u8 *p2) {
    *(u8 *)*(u32 *)p0 = p1;
    *(u32 *)p2 = (*(u32 *)p2 + 0x1);
    *(u32 *)p0 = (*(u32 *)p0 + 0x1);
}

#pragma thumb reset
