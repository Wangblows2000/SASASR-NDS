/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020c2ce0(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x78) = 0;
}

#pragma thumb reset
