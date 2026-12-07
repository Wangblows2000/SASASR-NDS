/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02077d7c(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u16 *)((u8 *)p0 + 0x4) = 0;
    *(u16 *)((u8 *)p0 + 0x6) = 0;
}

#pragma thumb reset
