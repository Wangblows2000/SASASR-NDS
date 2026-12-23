/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void string_put_char(u8 *p0, s32 p1) {
    if (*(u32 *)p0 != 0) {
        *(u8 *)*(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)p0 = (*(u32 *)p0 - 0x1);
    }
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x1);
}

#pragma thumb reset
