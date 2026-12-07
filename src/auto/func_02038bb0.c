/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02038bb0(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 0;
}

#pragma thumb reset
