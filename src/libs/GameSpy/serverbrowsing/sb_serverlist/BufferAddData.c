/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memcpy();

void BufferAddData(u8 *p0, s32 p1, s32 p2, u8 *p3) {
    memcpy(*(u32 *)p0);
    *(u32 *)p3 = (*(u32 *)p3 + (s32)p2);
    *(u32 *)p0 = (*(u32 *)p0 + (s32)p2);
}

#pragma thumb reset
